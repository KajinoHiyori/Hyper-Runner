//==========================================
// 
// ゲーム処理[game.h]
// Author : Kajino Hiyori
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "object2D.h"
#include "game.h"
#include "manager.h"
#include "input.h"
#include "sound.h"
#include "field.h"
#include "deadzone.h"
#include "loadscripts.h"
#include "particle.h"
#include "meshcylinder.h"
#include "debugproc.h"
#include "player.h"
#include "field.h"
#include "block.h"
#include "item.h"
#include "meshskin_flat.h"
#include "meshskin_cylinder.h"
#include "action.h"
#include "monkybar.h"
#include "monkybarevent.h"
#include "timer.h"
#include "goal.h"
#include "pendulum.h"
#include "factory.h"
#include "shutter.h"
#include "wallrun.h"

//=============================
// 静的メンバ変数宣言
//=============================
CPlayer* CGame::m_pPlayer = NULL;	// プレイヤーへのポインタ
CDeadZone* CGame::m_pDeadZone = NULL;		// デッドゾーンへのポインタ
CTimer* CGame::m_pTimer = NULL;		// タイマーへのポインタ
CGoal* CGame::m_pGoal = NULL;		// ゴールへのポインタ
CStageManager* CGame::m_pStageManager = NULL;	// ステージ管理へのポインタ

//=============================
// マクロ定義
//=============================
#define STAGE_LENGTH	(10000.0f)	// ステージ幅
#define GAME_TIME		(60)	// ゲーム時間
#define FIELD_SPACE		(200.0f)		// フィールド間の隙間
#define DEADZONE_POS	(D3DXVECTOR3(0.0f, -40.0f, 0.0f))	// デッドゾーン生成位置
#define PLAYER_START	(D3DXVECTOR3(0.0f, 0.0f, -STAGE_LENGTH))	// プレイヤー生成位置
//#define PLAYER_START	(D3DXVECTOR3(0.0f, 0.0f, -500.0f))	// プレイヤー生成位置
#define FACTORY_START	(-STAGE_LENGTH - 300.0f)	// 工場の生成位置
#define SET_FACTORY		(500)		// 工場の接地個数
#define TIMER_POS		(D3DXVECTOR3(640.0f, 100.0f, 0.0f))	// タイマー生成位置
#define GOAL_LINE		(4750.0f)	// ゴールの位置
// ファイルパス
#define BLOCK_SETTINGPATH		("data\\SCRIPTS\\block_game.txt")		// ゲーム内でのブロック設置情報
#define MONKYBAR_SETTINGPATH	("data\\SCRIPTS\\monkybar_game.txt")	// ゲーム内での雲梯設置情報
#define ITEM_SETTINGPATH		("data\\SCRIPTS\\item_game.txt")		// ゲーム内でのアイテム設置情報
#define MESHSKIN_PATH			("data\\SCRIPTS\\meshskin_flat.txt")	// メッシュスキンの設置情報
#define STAGE_PATH				("data\\SCRIPTS\\stage_game.txt")		// ステージ情報

//=============================
// コンストラクタ
//=============================
CGame::CGame(MODE mode) : CScene(mode)
{
	// 値のクリア
	m_state = STATE_NONE;
}

//=============================
// デストラクタ
//=============================
CGame::~CGame()
{
}

//=============================
// 初期化処理
//=============================
HRESULT CGame::Init(void)
{
	CManager::GetSound()->Play(CSound::BGM_GAME);
	// ステート初期化
	m_state = STATE_START;

	// ステージ管理処理
	if (m_pStageManager != NULL) return E_FAIL;
	m_pStageManager = CStageManager::Create();

	// プレイヤー生成
	if (m_pPlayer != NULL)return E_FAIL;
	// 使用されていない場合
	m_pPlayer = CPlayer::Create(PLAYER_START, D3DXVECTOR3(0.0f, D3DX_PI, 0.0f));

	// デッドゾーン生成
	if (m_pDeadZone != NULL) return E_FAIL;
	m_pDeadZone = CDeadZone::Create(DEADZONE_POS);
	
	// タイマーを生成
	if (m_pTimer != NULL) return E_FAIL;
	m_pTimer = CTimer::Create(TIMER_POS, GAME_TIME);

	// ゴールを生成
	if (m_pGoal != NULL) return E_FAIL;
	m_pGoal = CGoal::Create(GOAL_LINE);
	
	// フィールド生成
	CField::SetStage(STAGE_PATH);

	// ブロックを生成
	CBlock::LoadSetting(BLOCK_SETTINGPATH);
	CBlock::Create(D3DXVECTOR3(PLAYER_START.x, 500.0f, PLAYER_START.z), INIT_D3DVEC3, BLOCKIDX_FALL, true);
	CBlock::Create(D3DXVECTOR3(-400.0f, 500.0f, 500.0f), INIT_D3DVEC3, BLOCKIDX_FALL, true);

	// 雲梯情報を設定
	CMonkyBarEvent::LoadSetting(MONKYBAR_SETTINGPATH);

	// 振り子を生成
	CPendulum::Create(D3DXVECTOR3(PLAYER_START.x, 1200.0f, 500.0f));

	// 工場を生成
	CFactory::Setter(FACTORY_START, SET_FACTORY);

	// 走れる壁を生成
	CWallRun::Create(D3DXVECTOR3(-400.0f, 0.0f, 3000.0f), CWallRun::TYPE_LEFT);
	CWallRun::Create(D3DXVECTOR3(-400.0f, 0.0f, 3000.0f), CWallRun::TYPE_RIGHT);
	CWallRun::Create(D3DXVECTOR3(0.0f, 0.0f, -1500.0f), CWallRun::TYPE_RIGHT);
	CWallRun::Create(D3DXVECTOR3(0.0f, 0.0f, -1500.0f), CWallRun::TYPE_LEFT);

	// フェーズごとの表示管理
	m_pStageManager->DispSetter();

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CGame::Uninit(void)
{
	// 各ポインタのクリア
	m_pPlayer = NULL;	// プレイヤーへのポインタ
	m_pDeadZone = NULL;	// デッドゾーンへのポインタ
	m_pTimer = NULL;		// タイマーのクリア
	m_pGoal = NULL;			// ゴールへのポインタ
	m_pStageManager = NULL;	// ステージ管理へのポインタ
}

//=============================
// 更新処理
//=============================
void CGame::Update(void)
{
	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();
	
	if ((pKeyboard->GetTrigger(DIK_RETURN) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_START) == true) /* && CManager::GetFadeState() == CFade::STATE_FADENONE && m_state == STATE_END*/)
	{ // リザルトに遷移
		CManager::GetFade()->SetFade(CFade::TYPE_ALPHA, SCREEN_CENTER, COLOR_BLACK, CScene::MODE_RESULT);
	}

	if ((pKeyboard->GetTrigger(DIK_R) == true) /* && CManager::GetFadeState() == CFade::STATE_FADENONE && m_state == STATE_END*/)
	{ // リザルトに遷移
		CManager::GetFade()->SetFade(CFade::TYPE_ALPHA, SCREEN_CENTER, COLOR_BLACK, CScene::MODE_GAME);
	}

	// オブジェクトの表示管理
	m_pStageManager->DispManager();
}

//=============================
// 描画処理
//=============================
void CGame::Draw(void)
{
}