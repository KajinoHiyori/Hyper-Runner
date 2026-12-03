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

//=============================
// マクロ定義
//=============================
#define ENABLE_STAGESET	// ステージ配置情報
#undef	ENABLE_STAGESET	// ENABLE_STAGESETの無効化

//=============================
// 前方宣言
//=============================
class CPlayer;		// プレイヤークラス
class CDeadZone;		// デッドゾーンクラス
class CTimer;		// タイマークラス
class CGoal;		// ゴールクラス
//class CWall;		// 壁クラス
//class CMachine;		// マシンクラス
//class CGameUI;		// UIクラス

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
	//static CWall* GetWall(int nIdx){ return m_apWall[nIdx]; }
	//static CMachine* GetMachine(void) { return m_pMachine; }
	static CTimer* GetTimer(void) { return m_pTimer; }
	static CGoal* GetGoal(void) { return m_pGoal; }
	//static CPause* GetPause(void) { return m_pPause; }
	//static CGameUI* GetGameUI(void) { return m_pGameUI; }
	//static bool GetEnablePause(void) { return m_pPause->GetPauseState(); }

private:
	static CPlayer* m_pPlayer;		// プレイヤークラスへのポインタ
	static CDeadZone* m_pDeadZone;	// デッドゾーンへのポインタ
	//static CWall* m_apWall[MAX_GAMEWALL];		// 壁へのポインタ
	//static CMachine* m_pMachine;	// マシンクラスへのポインタ
	static CTimer* m_pTimer;		// タイマーへのポインタ
	static CGoal* m_pGoal;			// ゴールへのポインタ
	//static CPause* m_pPause;		// ポーズへのポインタ
	//static CGameUI* m_pGameUI;		// UIへのポインタ
	STATE m_state;					// 状態管理
};
#endif