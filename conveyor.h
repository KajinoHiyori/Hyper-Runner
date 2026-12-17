//==========================================
// 
// コンベア処理[conveyor.h]
// Author : Kajino Hiyori
// 
//==========================================
#ifndef _CONVEYOR_H_
#define _CONVEYOR_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "objectX.h"
#include "loadscripts.h"
#include "modelX.h"
#include "shadow.h"

//=============================
// マクロ定義
//=============================
#define NUM_ROLLER		(10)	// 1ブロック当たりの必要本数
//=============================
// 前方宣言
//=============================
class CPlayer;	// プレイヤークラス

//=============================
// コンベアクラス
//=============================
class CConveyor : public CObject
{
public:
	// モデルの種類
	typedef enum
	{
		TYPE_NORMAL = 0,	// 通常
		TYPE_FAST,			// 加速
		TYPE_SLOW,			// 減速
		TYPE_MAX
	}TYPE;

	CConveyor();
	~CConveyor();
	static CConveyor* Create(D3DXVECTOR3 pos, bool bDir);
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(D3DXVECTOR3 pos, bool bDir);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	bool OnCollision(D3DXVECTOR3 pos, float fRadius);
	D3DXVECTOR3 GetVtxMax(void);
	D3DXVECTOR3 GetVtxMin(void);
	float GetWidth(void) { return m_fWidth; }
	float GetDepth(void) { return m_fDepth; }
	float GetHeight(D3DXVECTOR3 pos);
	void SetPosition(D3DXVECTOR3 pos) { m_pos = pos; }
	D3DXVECTOR3 GetPosition(void) { return m_pos; }
	bool GetDirection(void) { return m_bDir; }
	void SetDispIdx(int nIdx) { m_nDispIdx = nIdx; }
	int GetDispIdx(void) { return m_nDispIdx; }
	bool GetDisp(void) { return m_bDisp; }
	void SetDisp(bool bDisp) { m_bDisp = bDisp; if (m_pShadow != NULL) { m_pShadow->SetDisp(m_bDisp); } }
	void Release(void) { CObject::Release(); if (m_pShadow != NULL) { m_pShadow->Release(); } }
	static bool SetStage(const char* pFilePath);
	static int GetNumAll(void) { return m_nNumAll; }

private:
	void RollerRotation(void);
	CShadow* m_pShadow;	// 影
	CModelX* m_apRoller[NUM_ROLLER];	// モデル情報
	D3DXVECTOR3 m_pos;	// 位置
	D3DXVECTOR3 m_rot;	// 角度
	float m_fWidth;		// 幅
	float m_fDepth;		// 奥行
	float m_fHeight;	// 高さ
	bool m_bDir;		// 回転方向[true : 加速 / false : 減速]
	int m_nDispIdx;		// 表示管理
	bool m_bDisp;		// 表示管理
	static int m_nNumAll;	// コンベアの総数
	static const char* m_apFilePath[TYPE_MAX];	// ファイルパス
};

#endif