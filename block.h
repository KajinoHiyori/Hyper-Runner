//========================================================
// 
// ブロック処理[block.h]
// Author : Kajino Hiyori _Create2026/06/02
//
//========================================================
#ifndef _BLOCK_H_
#define	_BLOCK_H_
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
#define MAX_BLOCK			(16)	// ブロックの種類の最大数
#define BLOCKIDX_BOUND		(3)	// バウンドブロック
#define BOUND_HEIGHT		(40.0f)	// バウンド時の高度
#define BLOCKIDX_TOLEFT		(6)	// 左移動ブロック
#define BLOCKIDX_TORIGHT	(7)	// 右移動ブロック

//=============================
// 前方宣言
//=============================
class CField;	// フィールドクラス
class CMagma;	// マグマクラス
class CShadow;	// 影

//=============================
// ブロッククラス
//=============================
class CBlock : public CObjectX
{
public:
	static CBlock* Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, int type, bool bGravity = true);
	CBlock(CObject::PRIORITY priority = CObject::PRIORITY_EVENTS);
	~CBlock();
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, int type, bool bGravity);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	bool Collision(D3DXVECTOR3* pos, D3DXVECTOR3 posOld, float fRadius, float fMargin);
	bool CollisionHeight(D3DXVECTOR3 pos, D3DXVECTOR3 posOld, float fHeight, float fMargin, bool bCollision);
	bool SetCollision(D3DXVECTOR3* pPos, float fRadius);
	float GetSize(void) { return m_fSize; }
	int GetType(void) { return m_nType; }
	bool GetGravity(void) { return m_bGravity; }
	D3DXVECTOR3 GetPosition(void) { return CObjectX::GetPosition(); }
	D3DXVECTOR3 GetRotation(void) { return CObjectX::GetRotation(); }
	void SetBound(void);
	void Release(void) { CObjectX::Release(); if (m_pShadow != NULL) { m_pShadow->Release(); } }
	static int GetNumAll(void) { return m_nNumAll; }
	static void LoadInfo(void);
	static void LoadSetting(const char* pFileName);
	static void SaveSetting(void);

private:
	void CollisionField(void);
	void CollisionMagma(CMagma* pMagma);
	void UpdateScale(void);
	void UpdateGame(void);
	static int m_nNumAll;	// 総数
	CShadow* m_pShadow;	// 影
	int m_nType;		// 種類
	D3DXVECTOR3 m_move;	// 移動量
	float m_fWidth;		// 横幅
	float m_fDepth;		// 奥行き
	float m_fLength;	// 対角線の長さ
	float m_fAngle;		// 対角線の角度
	float m_fSize;		// 当たり判定サイズ
	D3DXVECTOR3 m_scl;	// 拡大率
	bool m_bGravity;	// 重力
	bool m_bScaing;		// スケール管理
	int m_nStateCounter;	// ステート管理
	float m_fScaleCounter;	// スケールカウンター
	static char m_apModelName[MAX_BLOCK][MAX_STRING];	// モデル名
};

#endif