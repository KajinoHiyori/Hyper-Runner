//==========================================
// 
// 走れる壁処理[runwall.h]
// Author : Kajino Hiyori
// 
//==========================================
#ifndef _RUN_WALK_H_
#define _RUN_WALK_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "objectX.h"
#include "loadscripts.h"
#include "shadow.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================
class CPlayer;	// プレイヤークラス

//=============================
// 走れる壁クラス
//=============================
class CRunWall : public CObjectX
{
public:
	// 壁の種類
	typedef enum
	{
		TYPE_LEFT = 0,	// 左側に貼られている壁
		TYPE_RIGHT,	// 右側に貼られている壁
		TYPE_MAX
	}TYPE;

	CRunWall(CObject::PRIORITY priority = CObject::PRIORITY_EVENTS);
	~CRunWall();
	static CRunWall* Create(D3DXVECTOR3 pos, TYPE type);
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(D3DXVECTOR3 pos, TYPE type);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) { CObjectX::SetPosition(pos); }
	D3DXVECTOR3 GetPosition(void) { return CObjectX::GetPosition(); }
	bool Collision(D3DXVECTOR3 pos, bool bSide);
	void SetDispIdx(int nIdx) { m_nDispIdx = nIdx; }
	int GetDispIdx(void) { return m_nDispIdx; }
	bool GetDisp(void) { return m_bDisp; }
	void SetDisp(bool bDisp) { m_bDisp = bDisp; }
	static int GetNumAll(void) { return m_nNumAll; }

private:
	TYPE m_type;					// 種類
	float m_fSize;					// 値判定サイズ
	int m_nStateCounter;			// ステートカウンター
	int m_nDispIdx;		// 表示管理
	bool m_bDisp;		// 表示管理
	static int m_nNumAll;			// 走れる壁の総数
	static const char* m_pFileName;	// ファイル名
};

#endif