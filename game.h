//==========================================
// 
// ゲーム処理[game.h]
// Author : Kajino Hiyori
// 
//==========================================
#ifndef _GAME_H_
#define _GAME_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "manager.h"
#include "pause.h"
#include "stagemanager.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================
class CPlayer;		// プレイヤークラス
class CDeadZone;		// デッドゾーンクラス
class CTimer;		// タイマークラス
class CGoal;		// ゴールクラス
class COutside;		// 外景クラス
class CGameUI;		// ゲームUIクラス

//=============================
// ゲームクラス
//=============================
class CGame : public CScene
{
public:
	// ゲームの状態
	typedef enum 
	{
		STATE_NONE = 0,	// 初期化
		STATE_START,	// 開始待ち
		STATE_GAMING,	// ゲーム中
		STATE_CLEAR,	// クリア
		STATE_LOSER,	// 失敗
		STATE_END,		// 遷移待機
		STATE_MAX
	}STATE;

	CGame(MODE mode);
	~CGame();
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetState(STATE state) { m_state = state; }
	STATE GetState(void) { return m_state; }
	static CPlayer* GetPlayer(void) { return m_pPlayer; }
	static void DeletePlayer(void) { m_pPlayer = NULL; }
	static CDeadZone* GetDeadZone(void) { return m_pDeadZone; }
	static CTimer* GetTimer(void) { return m_pTimer; }
	static CGoal* GetGoal(void) { return m_pGoal; }
	static CStageManager* GetStageManager(void) { return m_pStageManager; }
	static CStageManager::PHASE GetPhase(void) { return m_pStageManager->GetPhase(); }
	static COutside* GetOutside(void) { return m_pOutside; }
	static CPause* GetPause(void) { return m_pPause; }
	static bool GetEnablePause(void) { return m_pPause->GetPauseState(); }
	static CGameUI* GetGameUI(void) { return m_pGameUI; }

private:
	static CPlayer* m_pPlayer;		// プレイヤークラスへのポインタ
	static CDeadZone* m_pDeadZone;	// デッドゾーンへのポインタ
	static CTimer* m_pTimer;		// タイマーへのポインタ
	static CGoal* m_pGoal;			// ゴールへのポインタ
	static CStageManager* m_pStageManager;	// ステージ管理へのポインタ
	static COutside* m_pOutside;	// 外景へのポインタ
	static CPause* m_pPause;		// ポーズ
	static CGameUI* m_pGameUI;		// ゲームUI
	STATE m_state;					// 状態管理
};
#endif