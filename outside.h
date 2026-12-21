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
#define SKY_LAYER	(2)	// 空のレイヤー数
#define NUM_SKY		(6)	// 設定する空の数
#define	TREE_TYPE	(2)	// 木の種類
#define TREE_DEPTH	(8)	// 木の生成数Z
#define TREE_LINE	(8)	// 木のライン数
#define NUM_TREE	(TREE_DEPTH * TREE_LINE)	// 生成する木の数

//=============================
// 前方宣言
//=============================
class CMeshSkinFlat;	// メッシュスキン
class CObjectWall;		// 壁クラス
class CModelX;			// モデルクラス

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
	void SetDispIdx(int nIdx) { m_nDispIdx = nIdx; }
	int GetDispIdx(void) { return m_nDispIdx; }
	void SetDisp(bool bDisp);
	bool GetDisp(void) { return m_bDisp; }
	float GetLine(void) { return m_fLine; }
private:
	CMeshSkinFlat* m_pRoad;	// 道情報
	CObjectWall* m_apSky[NUM_SKY];	// 壁情報
	CModelX* m_apTree[NUM_TREE];	// 木情報
	float m_fLine;	// 外景開始位置
	int m_nDispIdx;		// 表示管理
	bool m_bDisp;		// 表示管理
	static const char* m_apSkyPath[SKY_LAYER];	// 空のテクスチャ名
	static const char* m_apTreePath[TREE_TYPE];	// 木のモデル名
};

#endif