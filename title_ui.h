//========================================================
// 
// TitleUI処理[title_ui.h]
// Author : Kajino Hiyori
//
//========================================================
#ifndef _TITLE_UI_H_
#define	_TITLE_UI_H_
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
class CPolygon3D;	// ポリゴン情報

//=============================
// ゴールクラス
//=============================
class CTitleUI : public CObject
{
public:
	CTitleUI(CObject::PRIORITY priority = CObject::PRIORITY_UI);
	~CTitleUI();
	static CTitleUI* Create();
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}

private:
	CPolygon3D* m_pLogo;	// ポリゴン情報
	CPolygon3D* m_pStart;	// ポリゴン情報
};

#endif