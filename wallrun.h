//==========================================
// 
// 走れる壁処理[wallrun.h]
// Author : Kajino Hiyori
// 
//==========================================
#ifndef _RUN_WALK_H_
#define _RUN_WALK_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "objectX.h"
#include "loadscripts.h"
#include "shadow.h"
#include "player.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================

//=============================
// 走れる壁クラス
//=============================
class CWallRun : public CObjectX
{
public:
	// 壁の種類
	typedef enum
	{
		TYPE_LEFT = -1,	// 左側に貼られている壁
		TYPE_RIGHT = 1,	// 右側に貼られている壁
		TYPE_MAX
	}TYPE;

	// 設置ライン管理
	typedef enum
	{
		LINE_LEFT = 0,	// 移動ライン[左]
		LINE_CENTER,	// 移動ライン[中央]
		LINE_RIGHT,		// 移動ライン[右]
		LINE_MAX
	}LINE;

	CWallRun(CObject::PRIORITY priority = CObject::PRIORITY_EVENTS);
	~CWallRun();
	static CWallRun* Create(D3DXVECTOR3 pos, TYPE type, LINE line);
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(D3DXVECTOR3 pos, TYPE type, LINE line);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) { CObjectX::SetPosition(pos); }
	D3DXVECTOR3 GetPosition(void) { return CObjectX::GetPosition(); }
	int GetLine(void) { return m_nLine; }
	bool Collision(D3DXVECTOR3 pos);
	bool Collision(D3DXVECTOR3* pPos, D3DXVECTOR3 posOld, D3DXVECTOR3* pMove, float fMargine);
	bool Collision(D3DXVECTOR3 pos, bool bSide, float fMargine);
	bool CollisionSide(D3DXVECTOR3* pPos, D3DXVECTOR3 posOld, D3DXVECTOR3* pMove, float fMargine, CPlayer::MOVESTATE moveState);
	bool GetStick(void) { return m_bStick; }
	TYPE GetType(void) { return m_type; }
	void SetDispIdx(int nIdx) { m_nDispIdx = nIdx; }
	int GetDispIdx(void) { return m_nDispIdx; }
	bool GetDisp(void) { return m_bDisp; }
	void SetDisp(bool bDisp) { m_bDisp = bDisp; }
	static void LoadSetting(const char* pFileName);
	static int GetNumAll(void) { return m_nNumAll; }

private:
	int m_nLine;			// 現在いるライン
	TYPE m_type;			// 種類
	float m_fSize;			// 値判定サイズ
	int m_nStateCounter;	// ステートカウンター
	bool m_bStick;		// プレイヤーがくっついていたかを判定
	int m_nDispIdx;		// 表示管理
	bool m_bDisp;		// 表示管理
	static int m_nNumAll;			// 走れる壁の総数
	static const char* m_pFileName;	// ファイル名
};

#endif