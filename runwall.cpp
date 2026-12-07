//==========================================
// 
// 雲梯処理[runwall.h]
// Author : Kajino Hiyori
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "runwall.h"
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
#define RUN_WALKSET				("RUN_WALKSET")		// RUN_WALKSET
#define END_RUN_WALKSET			("END_RUN_WALKSET")	// END_RUN_WALKSET
#define RUN_WALKINFO			("RUN_WALKINFO")		// RUN_WALKINFO
#define END_RUN_WALKINFO		("END_RUN_WALKINFO")	// END_RUN_WALKINFO
#define NUMRUN_WALK				("NUMRUN_WALK")			// NUMRUN_WALK
// ファイルパス
#define RUN_WALKINFO_PATH		("data\\SCRIPTS\\runwall_info.txt")	// 雲梯情報

//=============================
// 静的メンバ変数宣言
//=============================
int CRunWall::m_nNumAll = 0;
const char* CRunWall::m_pFileName = "data\\MODEL\\parkour\\parkour000.x";

//=============================
// コンストラクタ
//=============================
CRunWall::CRunWall(CObject::PRIORITY priority): CObjectX(priority)
{
	m_nStateCounter = 0;		// ステート管理カウンター
	m_fSize = 0.0f;				// サイズ
	m_nDispIdx = -1;		// 表示管理
	m_bDisp = false;		// 表示管理
	m_nNumAll++;
}

//=============================
// デストラクタ
//=============================
CRunWall::~CRunWall()
{

}

//=============================
// 雲梯生成処理
//=============================
CRunWall* CRunWall::Create(D3DXVECTOR3 pos)
{
	CRunWall* pRunWall = NULL;

	if (pRunWall == NULL)
	{
		pRunWall = new CRunWall;	// インスタンス生成
		
		if (pRunWall != NULL)
		{ // インスタンス生成に成功
			// 雲梯の初期化処理
			pRunWall->Init(pos);

			return pRunWall;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CRunWall::Init(D3DXVECTOR3 pos)
{
	// オブジェクトにタイプを指定
	CObjectX::Init(pos, INIT_D3DVEC3, m_pFileName);
	CObjectX::SetType(CObject::TYPE_RUNWALL);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CRunWall::Uninit(void)
{
	// 総数の減算
	m_nNumAll--;

	// Xオブジェクトの終了処理
	CObjectX::Uninit();
}

//=============================
// 更新処理
//=============================
void CRunWall::Update(void)
{
	if (m_bDisp == false) return;	// 非表示の場合更新なし
	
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
}

//=============================
// 描画処理
//=============================
void CRunWall::Draw(void)
{
	if (m_bDisp == false) return;	// 非表示の場合更新なし
	
	// Xオブジェクトの描画処理
	CObjectX::Draw();
}

#define COLLISION	(20.0f)	// 雲梯との判定処理
//=============================
// プレイヤーとの判定処理
//=============================
bool CRunWall::Collision(D3DXVECTOR3 pos)
{
	D3DXVECTOR3 posWall = CObjectX::GetPosition();
	D3DXVECTOR3 vtxMaxWall = CObjectX::GetVtxMax();
	D3DXVECTOR3 vtxMinWall = CObjectX::GetVtxMin();
	if (posWall.z + vtxMinWall.z <= pos.z && posWall.z + vtxMaxWall.z >= pos.z)
	{
		return true;
	}
	return false;
}

//=============================
// ゲーム処理
//=============================
void CRunWall::UpdateGame(void)
{

}