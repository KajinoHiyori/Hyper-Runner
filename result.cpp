//==========================================
// 
// ゲーム処理[result.h]
// Author : Kajino Hiyori
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "object2D.h"
#include "result.h"
#include "result_ui.h"
#include "manager.h"
#include "input.h"
#include "sound.h"
#include "player.h"
#include "field.h"
#include "loadscripts.h"
#include "ranking_offline.h"
#include "particle.h"
#include "meshcylinder.h"
#include "debugproc.h"

//=============================
// 静的メンバ変数宣言
//=============================
CPlayer* CResult::m_pPlayer = NULL;
CResultUI* CResult::m_pResultUI = NULL;

//=============================
// マクロ定義
//=============================

//=============================
// コンストラクタ
//=============================
CResult::CResult(MODE mode, bool bClear) : CScene(mode)
{
	// 値のクリア
	m_state = STATE_NONE;
	m_bCrear = bClear;
}

//=============================
// デストラクタ
//=============================
CResult::~CResult()
{
}

//=============================
// 初期化処理
//=============================
HRESULT CResult::Init(void)
{
	CSound* pSound = CManager::GetSound();
	
	// ステート初期化
	m_state = STATE_STAGING;

	// プレイヤー生成
	if (m_pPlayer != NULL) return E_FAIL;
	m_pPlayer = CPlayer::Create(INIT_D3DVEC3, D3DXVECTOR3(0.0f, HALF_D3DXPI, 0.0f));

	if (m_bCrear == true)
	{
		pSound->Play(CSound::BGM_GAMECLEAR);
	}
	else if (m_bCrear == false)
	{ // ゲームオーバーモーションを指定
		m_pPlayer->SetGameOverMotion();
		pSound->Play(CSound::BGM_GAMEOVER);
	}

	// リザルトUI作成
	m_pResultUI = CResultUI::Create(m_bCrear);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CResult::Uninit(void)
{
	m_pPlayer = NULL;
	m_pResultUI = NULL;
}

//=============================
// 更新処理
//=============================
void CResult::Update(void)
{
	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();
	
	if ((pKeyboard->GetAnyTrigger() == true || pJoypad->GetAnyButton() == true) && CManager::GetFadeState() == CFade::STATE_FADENONE)
	{ // ランキングに遷移
		//CManager::GetFade()->SetFade(CFade::TYPE_ALPHA, SCREEN_CENTER, COLOR_WHITE, CScene::MODE_TITLE);
		//CManager::GetSound()->Play(CSound::SE_ENTER);
	}
}

//=============================
// 描画処理
//=============================
void CResult::Draw(void)
{
}