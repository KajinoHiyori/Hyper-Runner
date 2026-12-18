//==========================================
// 
// タイトル処理[title.cpp]
// Author : Kajino Hiyori
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "object2D.h"
#include "title.h"
#include "title_ui.h"
#include "object2D.h"
#include "result.h"
#include "manager.h"
#include "input.h"
#include "sound.h"
#include "player.h"
#include "field.h"
#include "loadscripts.h"
#include "particle.h"
#include "meshcylinder.h"
#include "debugproc.h"
#include "factory.h"
#include "shutter.h"

//=============================
// マクロ定義
//=============================
#define NEXT_MODE		(240)	//	次のモードに遷移するまでの間隔
#define VIBRATION		(3000)	// 振動強度
#define DECIDE_VIBTIME	(10)	// 選択時の振動時間
#define TYPE_FACTORY	(4)		// 演出用の工場を設定
#define NUM_FACTORY		(5)		// 演出用の工場の個数を指定
#define POS_PLAYER		(D3DXVECTOR3(-192.0f, 535.0f, -200.0f))	// 位置指定
#define ROT_PLAYER		(D3DXVECTOR3(0.0f, 0.71f, 0.0f))	// 位置指定
#define NUM_FACTORYLINE	(5)	// ライン
#define POS_FACTORY(x, z)	(D3DXVECTOR3(FACTORY_SIZE * (x - 2), 0.0f, FACTORY_SIZE * z))	// 工場位置
#define RAND_FACTORY(num)	(rand() % RAND_FACTORYTYPE + num)	// 工場の種類
#define POSX_TITLELOGO	(50.0f)	// タイトルUIのPOSY高度変更
#define POSY_TITLELOGO	(55.0f)	// タイトルUIのPOSY高度変更
#define POSZ_TITLELOGO	(1.0f)	// タイトルUIのPOSZ高度変更
#define POS_TITLELOGO	(D3DXVECTOR3(POS_PLAYER.x + POSX_TITLELOGO, POS_PLAYER.y + POSY_TITLELOGO, POS_PLAYER.z - POSZ_TITLELOGO))	// タイトルUIの位置

//=============================
// 静的メンバ変数宣言
//=============================
CPlayer* CTitle::m_pPlayer = NULL;	// プレイヤー
CTitleUI* CTitle::m_pTitleUI = NULL;	// UI

//=============================
// コンストラクタ
//=============================
CTitle::CTitle(MODE mode) : CScene(mode)
{
}

//=============================
// デストラクタ
//=============================
CTitle::~CTitle()
{
}

//=============================
// 初期化処理
//=============================
HRESULT CTitle::Init(void)
{
	// BGMの再生
	CSound* pSound = CManager::GetSound();
	pSound->Play(CSound::BGM_TITLE);

	// プレイヤーの用意
	m_pPlayer = CPlayer::Create(POS_PLAYER, ROT_PLAYER);
	m_pPlayer->SetTitleMotion();

	// UIの用意
	m_pTitleUI = CTitleUI::Create();

	// 演出用の工場を用意
	CFactory* pFactory = CFactory::Create(POS_FACTORY(2,0), D3DXVECTOR3(0.0f, D3DX_PI, 0.0f), TYPE_FACTORY);
	pFactory->SetDisp(true); 
	pFactory = NULL;

	for (int nCntFactory = 1; nCntFactory < NUM_FACTORY; nCntFactory++)
	{
		for (int nCntLine = 0; nCntLine < NUM_FACTORYLINE; nCntLine++)
		{
			int nRand = nCntLine * 2;
			if (nCntLine == NUM_FACTORYLINE - 1)
			{
				nRand = (nCntLine - 1) * 2;
			}
			pFactory = CFactory::Create(POS_FACTORY(nCntLine, nCntFactory), D3DXVECTOR3(0.0f, D3DX_PI, 0.0f), RAND_FACTORY(nRand));
			pFactory->SetDisp(true);
			pFactory = NULL;
		}
	}

	// シャッターを用意
	CShutter* pShutter = CShutter::Create(POS_FACTORY(0, NUM_FACTORYLINE));
	pShutter->SetDisp(true);
	return E_FAIL;
}

//=============================
// 終了処理
//=============================
void CTitle::Uninit(void)
{
	// ポインタのクリア
	m_pPlayer = NULL;
	m_pTitleUI = NULL;
}

//=============================
// 更新処理
//=============================
void CTitle::Update(void)
{
	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();
	CInputMouse* pMouse = CManager::GetInputMouse();

	// フェード情報
	CFade* pFade = CManager::GetFade();
	D3DXVECTOR3 pos = m_pPlayer->GetPosition();
	D3DXVECTOR3 rot = m_pPlayer->GetRotation();

	// 遷移
	if ((pKeyboard->GetAnyTrigger() == true
		|| pJoypad->GetAnyButton() == true)
		&& pFade->GetState() == CFade::STATE_FADENONE)
	{
		pFade->SetFade(CFade::TYPE_ALPHA, SCREEN_CENTER, COLOR_BLACK, CScene::MODE_GAME);
		CManager::GetSound()->Play(CSound::SE_ENTER);
		int nLeft = pJoypad->GetVibrationLeft();
		int nRight = pJoypad->GetVibrationRight();
		nLeft += VIBRATION;
		nRight += VIBRATION;
		pJoypad->SetVibration(nLeft, nRight, DECIDE_VIBTIME);
	}
}

//=============================
// 描画処理
//=============================
void CTitle::Draw(void)
{
}