//==========================================
// 
// シャッター処理[shutter.h]
// Author : Kajino Hiyori
// 
//==========================================
#ifndef _SHUTTER_H_
#define _SHUTTER_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "objectX.h"
#include "loadscripts.h"

//=============================
// マクロ定義
//=============================
//=============================
// 前方宣言
//=============================

//=============================
// シャッタークラス
//=============================
class CShutter : public CObjectX
{
public:
	CShutter(CObject::PRIORITY priority = CObject::PRIORITY_EVENTS);
	~CShutter();
	static CShutter* Create(D3DXVECTOR3 pos);
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(D3DXVECTOR3 pos);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) { CObjectX::SetPosition(pos); }
	D3DXVECTOR3 GetPosition(void) { return CObjectX::GetPosition(); }
	static int GetNumAll(void) { return m_nNumAll; }

private:
	int m_nType;			// 種類
	static int m_nNumAll;	// シャッターの総数
	static const char* m_pFilePath;	// シャッターのモデルパス
};

#endif