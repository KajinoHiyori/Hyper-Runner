//==========================================
// 
// 雲梯処理[monkybar.h]
// Author : Kajino Hiyori
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "monkybar.h"
#include "camera.h"
#include "input.h"
#include "color.h"
#include "debugproc.h"
#include "renderer.h"
#include "texture.h"
#include "scene.h"
#include "game.h"
#include "ranking.h"
#include "effect.h"
#include "player.h"
#include "field.h"

//=============================
// マクロ定義
//=============================
#define SIZE				(10.0f)	// モデルの基本サイズ
#define FIELD_NORMAL		(D3DXVECTOR3(0.0f, 1.0f, 0.0f))	// フィールド情報
#define NOT_JUMP			(1.35f)	// ジャンプの反転を停止
#define TRANSPOTATION		(10.0f)	// 運搬時の上昇値
#define APPEAR_JUMP			(D3DXVECTOR3(0.0f, 30.0f, 0.0f))	// 出現時の飛び跳ね処理
#define COLOR_SWITCH		(15)	// 点滅間隔
#define COLOR_SWITCH1		(10)	// 点滅間隔
#define APPEAR_TIME			(120)	// 出現時間
#define APPEAR_COLOR		(D3DXCOLOR(1.0f, 1.0f, 1.0f, 0.5f))	// 出現時の点滅色
#define BUMP_DELETE			(3.0f)	// 一定高度以上で削除
#define MARGINE				(0.1f)	// 余白
#define STARCOLOR_CHANGE	(0.05f)	// 色変更
#define DEFCOLOR			(2)			// デフォルト色の設定
#define SHADOW_POS			(D3DXVECTOR3(CObjectX::GetPosition().x, CObjectX::GetPosition().y + 5.0f, CObjectX::GetPosition().z))	// 影の位置
#define MONKYBARSET				("MONKYBARSET")		// MONKYBARSET
#define END_MONKYBARSET			("END_MONKYBARSET")	// END_MONKYBARSET
#define MONKYBARINFO			("MONKYBARINFO")		// MONKYBARINFO
#define END_MONKYBARINFO		("END_MONKYBARINFO")	// END_MONKYBARINFO
#define NUMMONKYBAR				("NUMMONKYBAR")			// NUMMONKYBAR
// ファイルパス
#define MONKYBARINFO_PATH		("data\\SCRIPTS\\monkybar_info.txt")	// 雲梯情報

//=============================
// 静的メンバ変数宣言
//=============================
int CMonkyBar::m_nNumAll = 0;
const char* CMonkyBar::m_pFileName = "data\\MODEL\\monkeybars\\monkeybar.x";

//=============================
// コンストラクタ
//=============================
CMonkyBar::CMonkyBar(CObject::PRIORITY priority): CObjectX(priority)
{
	m_nStateCounter = 0;		// ステート管理カウンター
	m_fSize = 0.0f;				// サイズ
	m_pShadow = NULL;			// 影
	m_nDispIdx = -1;		// 表示管理
	m_bDisp = false;		// 表示管理
	m_nNumAll++;
}

//=============================
// デストラクタ
//=============================
CMonkyBar::~CMonkyBar()
{

}

//=============================
// 雲梯生成処理
//=============================
CMonkyBar* CMonkyBar::Create(D3DXVECTOR3 pos)
{
	CMonkyBar* pMonkyBar = NULL;

	if (pMonkyBar == NULL)
	{
		pMonkyBar = new CMonkyBar;	// インスタンス生成
		
		if (pMonkyBar != NULL)
		{ // インスタンス生成に成功
			// 雲梯の初期化処理
			pMonkyBar->Init(pos);

			return pMonkyBar;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CMonkyBar::Init(D3DXVECTOR3 pos)
{
	// オブジェクトにタイプを指定
	CObjectX::Init(pos, INIT_D3DVEC3, m_pFileName);
	CObjectX::SetType(CObject::TYPE_MONKYBAR);
	
	// シャドウの生成
	if (m_pShadow != NULL) return E_FAIL;
	m_pShadow = CShadow::Create(CShadow::TYPE_SQUARE, pos, INIT_D3DVEC3, FIELD_WIDTH, CObjectX::GetVtxMax().z * 2.0f);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CMonkyBar::Uninit(void)
{
	// 総数の減算
	m_nNumAll--;

	// Xオブジェクトの終了処理
	CObjectX::Uninit();

	// 影の破棄
	m_pShadow = NULL;
}

//=============================
// 更新処理
//=============================
void CMonkyBar::Update(void)
{
	if (m_bDisp == false) return;
	
	// 過去の情報を保存
	CField* pField = NULL;
	CPlayer* pPlayer = NULL;
	
	switch (CManager::GetMode())
	{
	case CScene::MODE_TITLE:	// タイトル
	
		break;
	

	case CScene::MODE_GAME:	// ゲーム
		// ゲーム処理
		UpdateGame();
		break;

	case CScene::MODE_RESULT:	// リザルト
		
		break;
	}

	if (m_pShadow == NULL) return;
	// 影の位置更新
	m_pShadow->SetPosition(CObjectX::GetPosition());
}

//=============================
// 描画処理
//=============================
void CMonkyBar::Draw(void)
{
	if (m_bDisp == false) return;
	
	// Xオブジェクトの描画処理
	CObjectX::Draw();
}

#define COLLISION	(20.0f)	// 雲梯との判定処理
//=============================
// プレイヤーとの判定処理
//=============================
bool CMonkyBar::Collision(D3DXVECTOR3 pos)
{
	if (m_bDisp == false) return false;
	
	D3DXVECTOR3 posBar = CObjectX::GetPosition();
	D3DXVECTOR3 vtxMin = CObjectX::GetVtxMin();
	D3DXVECTOR3 vtxMax = CObjectX::GetVtxMax();
	float fLenHeight = sqrtf((posBar.y - pos.y) * (posBar.y - pos.y));
	float fLengthDepth = sqrtf((posBar.z - pos.z) * (posBar.z - pos.z));

	if (posBar.x + vtxMin.x <= pos.x		// X方向[左端]
		&& posBar.x + vtxMax.x >= pos.x	// X方向[右端]
		&& fLenHeight <= COLLISION			// Y方向の判定
		&& fLengthDepth <= COLLISION)	// Z方向の判定
	{
		return true;
	}

	return false;
}

//=============================
// ゲーム処理
//=============================
void CMonkyBar::UpdateGame(void)
{

}