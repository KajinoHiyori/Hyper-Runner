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
#define TREE_LINE	(2)		// 木のライン数
#define TREE_DIGIT	(16)	// 1ライン当たりの木の本数
#define NUM_TREE	(TREE_LINE * TREE_DIGIT)	// 木の本数
#define	TREE_TYPE	(2)	// 木の種類

//=============================
// 前方宣言
//=============================
class CBillboard;	// ビルボード
class CObjectX;		// モデル情報

//=============================
// ゴールクラス
//=============================
class CResultUI : public CObject
{
public:
	CResultUI(CObject::PRIORITY priority = CObject::PRIORITY_UI);
	~CResultUI();
	static CResultUI* Create(bool bClear);
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(bool bClear);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}

private:
	void InitClear(void);
	void InitOver(void);
	void UpdateClear(void);
	CBillboard* m_pText;	// テキスト表示
	CObjectX* m_apTree[NUM_TREE];	// 木の情報
	CObjectX* m_pRoad;				// 道モデル
	float m_fRotTree;	// 木の角度
	D3DXVECTOR3 m_posTree;	// 木の位置
	bool m_bClear;	// クリアフラグ
	static const char* m_apGameOverPath[NUM_RESULTUITEXTURE];	// テクスチャ名
	static const char* m_apGameClearPath[NUM_RESULTUITEXTURE];	// テクスチャ名
	static const char* m_apTreePath[TREE_TYPE];	// 木のモデル名
};

#endif