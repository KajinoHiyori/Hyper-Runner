//==========================================
// 
// 数字エフェクト処理[numeffect_billboard.h]
// Author : Kajino Hiyori
// 
//==========================================
#ifndef _NUMEFFECT_BILLBOARD_H_
#define _NUMEFFECT_BILLBOARD_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "objectBillboardAnim.h"

//=============================
// 前方宣言
//=============================
class CMeshField;	// メッシュフィールドクラス

//=============================
// 数字エフェクトクラス
//=============================
class CNumEffectBillboard : public CBillboardAnim
{
public:
	CNumEffectBillboard(CObject::PRIORITY priority = CObject::PRIOTITY_ADDALPHA);
	~CNumEffectBillboard();
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXVECTOR3 move, D3DXCOLOR col, float fSize);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}
	static CNumEffectBillboard* Create(D3DXVECTOR3 pos, D3DXVECTOR3 move, D3DXCOLOR col, float fSize);
	static int GetNumAll(void) { return m_nNumAll; }

private:
	static const char* m_pFilename;		// テクスチャ名
	D3DXVECTOR3 m_move;	// 移動量
	D3DXCOLOR m_col;		// 数字エフェクトの状態
	static int m_nNumAll;	// 数字エフェクトの総数
};

#endif