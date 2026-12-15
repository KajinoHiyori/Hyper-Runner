//========================================================
// 
// ブロック処理[block.h]
// Author : Kajino Hiyori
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
#include "shadowST.h"

//=============================
// マクロ定義
//=============================
#define MAX_BLOCK			(16)	// ブロックの種類の最大数
#define BOUND_HEIGHT		(40.0f)	// バウンド時の高度
#define BLOCKIDX_TOLEFT		(4)	// 左移動ブロック
#define BLOCKIDX_TORIGHT	(5)	// 右移動ブロック
#define BLOCKIDX_BOUND		(6)	// バウンドブロック
#define BLOCKIDX_FALL		(7)	//落下ブロック
#define BLOCKIDX_SLOW		(8)	// 鈍化ブロック

//=============================
// 前方宣言
//=============================
class CField;	// フィールドクラス
class CDeadZone;	// デッドゾーンクラス
class CShadow;	// 影
class CPlayer;	// プレイヤー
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
	void Release(void) { CObjectX::Release(); if (m_pShadow != NULL) { m_pShadow->Release(); } if (m_pShadowST != NULL) { m_pShadowST->Release(); } }
	void SetDispIdx(int nIdx) { m_nDispIdx = nIdx; }
	int GetDispIdx(void) { return m_nDispIdx; }
	bool GetDisp(void) { return m_bDisp; }
	void SetDisp(bool bDisp);
	static int GetNumAll(void) { return m_nNumAll; }
	static void LoadInfo(void);
	static void LoadSetting(const char* pFileName);
	static void SaveSetting(void);

private:
	void CollisionField(void);
	void CollisionDeadZone(CDeadZone* pDeadZone);
	void UpdateScale(void);
	void UpdateGame(void);
	void UpdateFall(CPlayer* pPlayer);
	static int m_nNumAll;	// 総数
	CShadow* m_pShadow;	// 影
	CShadowST* m_pShadowST;	// 影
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
	int m_nDispIdx;		// 表示管理
	bool m_bDisp;		// 表示管理
	static char m_apModelName[MAX_BLOCK][MAX_STRING];	// モデル名
};

#endif