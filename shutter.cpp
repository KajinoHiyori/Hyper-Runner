//==========================================
// 
// シャッター処理[shutter.h]
// Author : Kajino Hiyori
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "shutter.h"
#include "texture.h"
#include "effect.h"
#include "manager.h"
#include "camera.h"
#include "polygon3D.h"
#include "input.h"
#include "debugproc.h"
#include "player.h"
#include "scene.h"
#include "game.h"
#include "stagemanager.h"

//=============================
// マクロ定義
//=============================
#define WALL_POSX		(670.0f)	// 壁の生成位置
#define WALL_WIDTH		(2500.0f)	// 壁の横幅
#define WALL_HEIGHT		(1500.0f)	// 壁の高度
#define TOPWALL_POSY	(650.0f)	// 壁の生成位置
#define TOPWALL_WIDTH	(WALL_POSX)	// 壁の横幅
#define TOPWALL_HEIGHT	(WALL_HEIGHT - TOPWALL_POSY)	// 壁の高度
#define FLICKER			(1.0f)		// ちらつき軽減
#define SHUTTER_UP		(5.0f)		// シャッター上昇値
#define SHUTTER_OPEN	(650.0f)	// シャッター開放値
#define UP_START		(3000.0f)	// シャッター上昇開始位置

//=============================
// 静的メンバ変数宣言
//=============================
int CShutter::m_nNumAll = 0;
const char* CShutter::m_apFilePath[CShutter::TYPE_MAX] =
{
	"data\\MODEL\\factory\\shutter00.x",
	"data\\MODEL\\factory\\shutter01.x",
};

//=============================
// コンストラクタ
//=============================
CShutter::CShutter()
{
	m_nDispIdx = -1;
	m_bDisp = false;		// 表示管理
	m_state = STATE_CLOSED;		// シャッター状態
	m_nNumAll++;
}

//=============================
// デストラクタ
//=============================
CShutter::~CShutter()
{

}

//=============================
// シャッター生成処理
//=============================
CShutter* CShutter::Create(D3DXVECTOR3 pos)
{
	CShutter* pShutter = NULL;

	if (pShutter == NULL)
	{
		pShutter = new CShutter;	// インスタンス生成
		
		if (pShutter != NULL)
		{ // インスタンス生成に成功
			// シャッターの初期化処理
			pShutter->Init(pos);

			return pShutter;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CShutter::Init(D3DXVECTOR3 pos)
{
	m_pos = pos;
	m_apModelX[TYPE_FRAME] = CModelX::Create(pos, INIT_D3DVEC3, m_apFilePath[TYPE_FRAME], false);
	m_apModelX[TYPE_SHUTTER] = CModelX::Create(pos, INIT_D3DVEC3, m_apFilePath[TYPE_SHUTTER], false);
	// オブジェクトにタイプを指定
	CObject::SetType(CObject::TYPE_SHUTTER);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CShutter::Uninit(void)
{
	// 総数の減算
	m_nNumAll--;

	// モデルの終了処理
	for (int nCnt = 0; nCnt < TYPE_MAX; nCnt++)
	{
		SAFE_UNINIT(m_apModelX[nCnt]);
	}
}

//=============================
// 更新処理
//=============================
void CShutter::Update(void)
{
	if (CManager::GetMode() != CScene::MODE_GAME) return;	// ゲーム中でない場合は早期リターン

	// ステート更新処理
	UpdateState(static_cast<CGame*>(CManager::GetScene())->GetPlayer());

	// ステート管理処理
	StateManager();

	if (CManager::GetCamera()->GetPosV().z >= m_pos.z)
	{ // カメラより奥に行ったら非表示
		Release();
	}
}

//=============================
// 描画処理
//=============================
void CShutter::Draw(void)
{

	return;

	if (m_bDisp == false) return;	// 非表示中は処理を無視
	
	// モデルの描画処理
	for (int nCnt = 0; nCnt < TYPE_MAX; nCnt++)
	{
		if (m_apModelX[nCnt] == NULL) continue;
		m_apModelX[nCnt]->Draw();
	}
}

//=============================
// ステート更新処理
//=============================
void CShutter::UpdateState(CPlayer* pPlayer)
{
	if (pPlayer == NULL || CManager::GetMode() != CScene::MODE_GAME) return;
	float fPosZ = pPlayer->GetPosition().z;
	if (m_state == STATE_CLOSED && m_pos.z - fPosZ <= UP_START)
	{
		m_state = STATE_UP;
		//static_cast<CGame*>(CManager::GetScene())->GetStageManager()->AddPhase();	// フェーズを変える
	}
}

//=============================
// ステート管理処理
//=============================
void CShutter::StateManager(void)
{
	if (m_state != STATE_UP || m_apModelX[TYPE_SHUTTER] == NULL) return;

	D3DXVECTOR3 pos = m_apModelX[TYPE_SHUTTER]->GetPosition();
	pos.y += SHUTTER_UP;
	if (pos.y >= SHUTTER_OPEN)
	{
		pos.y = SHUTTER_OPEN;
		m_state = STATE_OPEND;
	}
	m_apModelX[TYPE_SHUTTER]->SetPosition(pos);
}
