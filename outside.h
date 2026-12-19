//========================================================
// 
// Outside処理[outside.h]
// Author : Kajino Hiyori
//
//========================================================
#ifndef _OUTSIDE_H_
#define	_OUTSIDE_H_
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
class CMeshSkinFlat;	// メッシュスキン

//=============================
// ゴールクラス
//=============================
class COutside : public CObject
{
public:
	COutside(CObject::PRIORITY priority = CObject::PRIORITY_EVENTS);
	~COutside();
	static COutside* Create(float fLine);
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(float fLine);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}
	void SetDisp(bool bDisp) { m_bDisp = bDisp; }
	bool GetDisp(void) { return m_bDisp; }
private:
	CMeshSkinFlat* m_pRoad;	// 道情報
	bool m_bDisp;	// 表示管理
};

#endif