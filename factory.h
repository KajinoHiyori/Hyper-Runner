//==========================================
// 
// 工場処理[factory.h]
// Author : Kajino Hiyori
// 
//==========================================
#ifndef _FACTORY_H_
#define _FACTORY_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "objectX.h"
#include "loadscripts.h"

//=============================
// マクロ定義
//=============================
#define NUM_FACTORYTYPE		(8)	// 工場の種類
#define RAND_FACTORYTYPE	(2)	// ランダム値
#define FACTORY_SIZE		(400.0f)	// 工場のサイズ

//=============================
// 前方宣言
//=============================

//=============================
// 工場クラス
//=============================
class CFactory : public CObjectX
{
public:
	CFactory(CObject::PRIORITY priority = CObject::PRIORITY_EVENTS);
	~CFactory();
	static CFactory* Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, int Type);
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, int nType);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) { CObjectX::SetPosition(pos); }
	D3DXVECTOR3 GetPosition(void) { return CObjectX::GetPosition(); }
	void SetDispIdx(int nIdx) { m_nDispIdx = nIdx; }
	int GetDispIdx(void) { return m_nDispIdx; }
	bool GetDisp(void) { return m_bDisp; }
	void SetDisp(bool bDisp) { m_bDisp = bDisp; }
	static int GetNumAll(void) { return m_nNumAll; }
	static void Setter(float fStart, int nDigit);

private:
	int m_nType;			// 種類
	int m_nDispIdx;		// 表示管理
	bool m_bDisp;		// 表示管理
	static int m_nNumAll;	// 工場の総数
	static const char* m_apFilePath[NUM_FACTORYTYPE];	// 工場のモデルパス
};

#endif