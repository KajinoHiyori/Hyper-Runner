//==========================================
// 
// fog処理[fog.h]
// Author : Kajino Hiyori
// 
//==========================================
#ifndef _FOG_H_
#define _FOG_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"

//=============================
// Fogクラス
//=============================
class CFog
{
public:
	CFog();
	~CFog();
	HRESULT Init(void);
	void Uninit(void);
	void SetAll(bool bFog) { m_bEnableAll = bFog; }
	void SetEnable(bool bEnable);
	void Set(float fStart, float fEnd, D3DXCOLOR col);
	float GetStart(void) { return m_fStart; }
	float GetEnd(void) { return m_fEnd; }

private:
	float m_fStart;		// 開始値
	float m_fEnd;		// 終了
	D3DXCOLOR m_col;	// 色
	bool m_bEnable;		// 使用状態
	bool m_bEnableAll;	// 全体でのfogの使用状態
};
#endif	_FOG_H_