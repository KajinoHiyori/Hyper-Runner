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
#include "modelX.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================
class CPlayer;	// プレイヤークラス

//=============================
// シャッタークラス
//=============================
class CShutter : public CObject
{
public:
	// モデルの種類
	typedef enum
	{
		TYPE_FRAME = 0,	// 外枠
		TYPE_SHUTTER,	// シャッター
		TYPE_MAX
	}TYPE;

	// シャッター状態
	typedef enum
	{
		STATE_CLOSED = 0,	// 閉まっている
		STATE_UP,			// シャッターが上がる
		STATE_OPEND,		// 開いている
	}STATE;

	CShutter();
	~CShutter();
	static CShutter* Create(D3DXVECTOR3 pos);
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(D3DXVECTOR3 pos);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) { m_pos = pos; }
	D3DXVECTOR3 GetPosition(void) { return m_pos; }
	void SetDispIdx(int nIdx) { m_nDispIdx = nIdx; }
	int GetDispIdx(void) { return m_nDispIdx; }
	bool GetDisp(void) { return m_bDisp; }
	void SetDisp(bool bDisp) { m_bDisp = bDisp; }
	static int GetNumAll(void) { return m_nNumAll; }

private:
	void UpdateState(CPlayer* pPlayer);
	void StateManager(void);
	CModelX* m_apModelX[TYPE_MAX];	// モデル情報
	D3DXVECTOR3 m_pos;	// 位置
	STATE m_state;		// シャッター状態
	int m_nDispIdx;		// 表示管理
	bool m_bDisp;		// 表示管理
	static int m_nNumAll;	// シャッターの総数
	static const char* m_apFilePath[TYPE_MAX];	// シャッターのモデルパス
};

#endif