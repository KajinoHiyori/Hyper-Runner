//==========================================
// 
// デッドゾーン処理[deadzone.h]
// Author : Kajino Hiyori
// 
//==========================================
#ifndef _DEADZONE_H_
#define _DEADZONE_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "objectField.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================

//=============================
// デッドゾーンクラス
//=============================
class CDeadZone : public CObjectField
{
public:
	// テクスチャの種類
	typedef enum
	{
		TYPE_000 = 0,	// テクスチャ000
		TYPE_001,		// テクスチャ001
		TYPE_MAX
	}TYPE;

	CDeadZone(CObject::PRIORITY priority = CObject::PRIORITY_DEADZONE);
	~CDeadZone();
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(D3DXVECTOR3 pos);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}
	float GetHeight(D3DXVECTOR3 pos) { return CObjectField::GetHeight(pos); }
	static CDeadZone* Create(D3DXVECTOR3 pos);
	static int GetNumAll(void) { return m_nNumAll; }

private:
	static const char* m_apFilenameType[TYPE_MAX];		// テクスチャ名
	static int m_nNumAll;	// デッドゾーンの総数
};

#endif