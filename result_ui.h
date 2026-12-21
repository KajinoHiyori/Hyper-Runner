//========================================================
// 
// ResultUI処理[result_ui.h]
// Author : Kajino Hiyori
//
//========================================================
#ifndef _RESULT_UI_H_
#define	_RESULT_UI_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"

//=============================
// マクロ定義
//=============================
#define NUM_RESULTUITEXTURE	(2)	// リザルトUIのテクスチャ数

//=============================
// 前方宣言
//=============================

//=============================
// ゴールクラス
//=============================
class CResultUI : public CObject
{
public:
	CResultUI(CObject::PRIORITY priority = CObject::PRIORITY_UI);
	~CResultUI();
	static CResultUI* Create();
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}

private:
	static const char* m_apTexturePath[NUM_RESULTUITEXTURE];	// テクスチャ名
};

#endif