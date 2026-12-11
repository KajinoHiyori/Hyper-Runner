//==========================================
// 
// 数字エフェクト処理[numbereffect.h]
// Author : Kajino Hiyori
// 
//==========================================
#ifndef _NUMBER_EFFECT_H_
#define _NUMBER_EFFECT_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object3DAnim.h"

//=============================
// 前方宣言
//=============================
class CMeshField;	// メッシュフィールドクラス

//=============================
// 数字エフェクトクラス
//=============================
class CNumberEffect : public CObject3DAnim
{
public:
	CNumberEffect(CObject::PRIORITY priority = CObject::PRIOTITY_ADDALPHA);
	~CNumberEffect();
	static CNumberEffect* Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, D3DXVECTOR3 move, D3DXCOLOR col, float fSize);
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, D3DXVECTOR3 move, D3DXCOLOR col, float fSize);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}
	static int GetNumAll(void) { return m_nNumAll; }

private:
	D3DXVECTOR3 m_move;	// 移動量
	D3DXCOLOR m_col;		// 数字エフェクトの状態
	static int m_nNumAll;	// 数字エフェクトの総数
	static const char* m_pFilename;		// テクスチャ名
};

#endif