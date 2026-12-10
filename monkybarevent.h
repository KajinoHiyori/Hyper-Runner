//==========================================
// 
// 雲梯一括管理処理[monkybarevent.h]
// Author : Kajino Hiyori
// 
//==========================================
#ifndef _MONKYBAR_EVENT_H_
#define _MONKYBAR_EVENT_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================
class CMonkyBar;	// 雲梯[1本]クラス
class CPlayer;		// プレイヤークラス

//=============================
// 雲梯一括管理クラス
//=============================
class CMonkyBarEvent : public CObject
{
public:
	CMonkyBarEvent(CObject::PRIORITY priority = CObject::PRIORITY_EVENTS);
	~CMonkyBarEvent();
	static CMonkyBarEvent* Create(D3DXVECTOR3 pos, int nNum);
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(D3DXVECTOR3 pos, int nNum);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}
	void Release(void);
	CMonkyBarEvent* CollisionArea(D3DXVECTOR3 pos, CPlayer* pPlayer);
	CMonkyBar* CollisionBar(int nKey, int nKeyOld);
	float GetFront(void) { return m_fFront; }
	void SetDispIdx(int nIdx);
	int GetDispIdx(void) { return m_nDispIdx; }
	bool GetDisp(void) { return m_bDisp; }
	void SetDisp(bool bDisp);
	static void LoadSetting(const char* pFileName);

private:
	CMonkyBar** m_apBar;	// 雲梯
	D3DXVECTOR3 m_pos;	// 基準位置
	int m_nNumBar;	// 雲梯の本数
	int m_nIdxCollision;	// 現在接地中の雲梯
	float m_fLeft;	// 左端
	float m_fRight;	// 右端
	float m_fDepth;	// 奥
	float m_fFront;	// 手前
	int m_nDispIdx;		// 表示管理
	bool m_bDisp;		// 表示管理
	bool m_bCurrent;	// 過去にぶら下がっていたか
};

#endif
