//========================================================
// 
// GameUI処理[game_ui.cpp]
// Author : Kajino Hiyori
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "game.h"
#include "game_ui.h"
#include "polygon3D.h"
#include "texture.h"
#include "manager.h"
#include "player.h"

//=============================
// マクロ定義
//=============================
#define UI_RATE			(0.2f)	// UIの拡大率
#define UI_WIDTH		(640.0f * UI_RATE)	// UIの幅
#define UI_HEIGHT		(360.0f * UI_RATE)	// UIの高さ
#define POS_WALLRUN		(D3DXVECTOR3(200.0f, 450.0f, -2500.0f))
#define POS_PENDULUM	(D3DXVECTOR3(-200.0f, 450.0f, -4700.0f))
#define POS_MONKYBAR	(D3DXVECTOR3(200.0f, 250.0f, -6500.0f))
#define POS_BOUND		(D3DXVECTOR3(-200.0f, 350.0f, -7500.0f))
#define POS_MOVE		(D3DXVECTOR3(200.0f, 150.0f, -8500.0f))

//=============================
// 静的メンバ変数
//=============================
const char* CGameUI::m_apTexturePath[CGameUI::TYPE_MAX] =
{
	"data\\TEXTURE\\game\\gameUI000.png",	// 壁走り
	"data\\TEXTURE\\game\\gameUI001.png",	// 振り子
	"data\\TEXTURE\\game\\gameUI002.png",	// 雲梯
	"data\\TEXTURE\\game\\gameUI003.png",	// バウンドブロック
	"data\\TEXTURE\\game\\gameUI004.png",	// 移動
};

//=============================
// コンストラクタ
//=============================
CGameUI::CGameUI(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	for (int nCnt = 0; nCnt < TYPE_MAX; nCnt++)
	{
		m_apUI[nCnt] = NULL;
	}
}

//=============================
// デストラクタ
//=============================
CGameUI::~CGameUI()
{

}

//=============================
// GameUI生成処理
//=============================
CGameUI* CGameUI::Create(void)
{
	CGameUI* pGameUI = NULL;	// オブジェクトへのポインタを用意
	if (pGameUI == NULL)
	{ // NULLが設定できている場合
		pGameUI = new CGameUI;
		if (pGameUI != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pGameUI->Init();

			// 種類設定
			pGameUI->SetType(TYPE_GAMEUI);

			return pGameUI;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CGameUI::Init()
{
	CTexture* pTexture = CManager::GetTexture();
	D3DXVECTOR3 aPos[TYPE_MAX] = { POS_WALLRUN , POS_PENDULUM ,POS_MONKYBAR ,POS_BOUND, POS_MOVE };

	for (int nCnt = 0; nCnt < TYPE_MAX; nCnt++)
	{
		m_apUI[nCnt] = CPolygon3D::Create(aPos[nCnt], INIT_D3DVEC3, COLOR_WHITE, UI_WIDTH, UI_HEIGHT);
		m_apUI[nCnt]->SetTextureIdx(pTexture->Register(m_apTexturePath[nCnt]));
	}

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CGameUI::Uninit(void)
{
	for (int nCnt = 0; nCnt < TYPE_MAX; nCnt++)
	{ // ポリゴンの破棄
		SAFE_UNINIT(m_apUI[nCnt]);
	}
}

//=============================
// 更新処理
//=============================
void CGameUI::Update(void) 
{
	CPlayer* pPlayer = static_cast<CGame*>(CManager::GetScene())->GetPlayer();
	if (pPlayer == NULL) return;

	D3DXVECTOR3 posPlayer = pPlayer->GetPosition();
	for (int nCnt = 0; nCnt < TYPE_MAX; nCnt++)
	{ // プレイヤーの方向に面を向ける
		if (m_apUI[nCnt] == NULL) continue;
		D3DXVECTOR3 vecDir = posPlayer - m_apUI[nCnt]->GetPosition();
		D3DXVec3Normalize(&vecDir, &vecDir);
		D3DXVECTOR3 rot = INIT_D3DVEC3;
		rot.y = atan2f(-vecDir.x, -vecDir.z);
		m_apUI[nCnt]->SetRotation(rot);

	}
}

//=============================
// 描画処理
//=============================
void CGameUI::Draw(void)
{
	for (int nCnt = 0; nCnt < TYPE_MAX; nCnt++)
	{ // ポリゴンの描画
		if (m_apUI[nCnt] == NULL) continue;
		//m_apUI[nCnt]->Draw();
	}
}