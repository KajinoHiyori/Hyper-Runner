//==========================================
// 
// 雲梯処理[monkybar.h]
// Author : Kajino Hiyori
// 
//==========================================
#ifndef _MONKY_BAR_H_
#define _MONKY_BAR_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "objectX.h"
#include "loadscripts.h"
#include "shadow.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================
class CPlayer;	// プレイヤークラス

//=============================
// 雲梯クラス
//=============================
class CMonkyBar : public CObjectX
{
public:
	CMonkyBar(CObject::PRIORITY priority = CObject::PRIORITY_EVENTS);
	~CMonkyBar();
	static CMonkyBar* Create(D3DXVECTOR3 pos);
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(D3DXVECTOR3 pos);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) { CObjectX::SetPosition(pos); }
	D3DXVECTOR3 GetPosition(void) { return CObjectX::GetPosition(); }
	static int GetNumAll(void) { return m_nNumAll; }
	bool Collision(D3DXVECTOR3 pos);
	void Release(void) { CObjectX::Release(); if (m_pShadow != NULL) { m_pShadow->Release(); } }
	void SetDispIdx(int nIdx) { m_nDispIdx = nIdx; }
	int GetDispIdx(void) { return m_nDispIdx; }
	bool GetDisp(void) { return m_bDisp; }
	void SetDisp(bool bDisp) { m_bDisp = bDisp; }

private:
	void UpdateGame(void);
	CShadow* m_pShadow;			// 影情報
	TYPE m_type;					// 種類
	float m_fSize;					// 値判定サイズ
	int m_nStateCounter;			// ステートカウンター
	int m_nDispIdx;		// 表示管理
	bool m_bDisp;		// 表示管理
	static int m_nNumAll;			// 雲梯の総数
	static const char* m_pFileName;	// ファイル名
};

#endif