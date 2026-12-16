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

//=============================
// マクロ定義
//=============================
#define NUM_ROLLER	(10)	// 1ブロック当たりの必要本数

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
	CConveyor();
	~CConveyor();
	static CConveyor* Create(D3DXVECTOR3 pos);
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(D3DXVECTOR3 pos);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	bool Collision(D3DXVECTOR3* pPos, D3DXVECTOR3 posOld, float fRadius, float fMargin);
	bool CollisionHeight(D3DXVECTOR3 pos, D3DXVECTOR3 posOld, float fHeight, float fMargin, bool bCollision);
	D3DXVECTOR3 GetVtxMax(void);
	D3DXVECTOR3 GetVtxMin(void);
	float GetDepth(void) { return m_fDepth; }
	void SetPosition(D3DXVECTOR3 pos) { m_pos = pos; }
	D3DXVECTOR3 GetPosition(void) { return m_pos; }
	bool GetDirection(void) { return m_bDir; }
	void SetDispIdx(int nIdx) { m_nDispIdx = nIdx; }
	int GetDispIdx(void) { return m_nDispIdx; }
	bool GetDisp(void) { return m_bDisp; }
	void SetDisp(bool bDisp) { m_bDisp = bDisp; }
	static int GetNumAll(void) { return m_nNumAll; }

private:
	CModelX* m_apRoller[NUM_ROLLER];	// モデル情報
	D3DXVECTOR3 m_pos;	// 位置
	D3DXVECTOR3 m_rot;	// 角度
	float m_fWidth;		// 横幅
	float m_fDepth;		// 奥行き
	float m_fLength;	// 対角線の長さ
	float m_fAngle;		// 対角線の角度
	bool m_bDir;		// 回転方向[true : 加速 / false : 減速]
	int m_nDispIdx;		// 表示管理
	bool m_bDisp;		// 表示管理
	static int m_nNumAll;	// コンベアの総数
};

#endif