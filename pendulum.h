//========================================================
// 
// Pendulum処理[pendulun.h]
// Author : Kajino Hiyori
//
//========================================================
#ifndef _PENDULUM_H_
#define	_PENDULUM_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"
#include "loadscripts.h"

//=============================
// マクロ定義
//=============================
#define NUM_LAMPVTX	(4)	// ランプの面頂点数
#define LENGTH_PENDULUM	(150.0f)	// 振り子の長さ

//=============================
// 前方宣言
//=============================
class CModel;	// モデルクラス
class CPlayer;	// プレイヤークラス

//=============================
// 振り子クラス
//=============================
class CPendulum : public CObject
{
public:
	// モデルの種類
	typedef enum
	{
		MODEL_CORD,		// [00] コード
		MODEL_LAMP,		// [01] ランプ
		MODEL_LIGHT,	// [02] 光	 
		MODEL_MAX
	}MODEL;

	// 振り子の状態
	typedef enum
	{
		STATE_NONE = 0,	// 待機
		STATE_BACK,		// 画面奥に揺れる
		STATE_FRONT,	// 手前に揺れる
		STATE_MAX
	}STATE;

	CPendulum(CObject::PRIORITY priority = CObject::PRIORITY_EVENTS);
	~CPendulum();
	static CPendulum* Create(D3DXVECTOR3 pos);
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(D3DXVECTOR3 pos);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) { m_pos = pos; }
	D3DXVECTOR3 GetPosition(void) { return m_pos; }
	D3DXVECTOR3 GetRotation(void) { return m_rot; }
	bool Collision(D3DXVECTOR3* pPos, D3DXVECTOR3* pRot, D3DXVECTOR3 posOld, CPlayer* pPlayer);
	STATE GetState(void) { return m_state; }
	void SetDispIdx(int nIdx) { m_nDispIdx = nIdx; }
	int GetDispIdx(void) { return m_nDispIdx; }
	bool GetDisp(void) { return m_bDisp; }
	void SetDisp(bool bDisp) { m_bDisp = bDisp; }
	static HRESULT LoadSetting(const char* pFileName);

private:
	float GetHeight(D3DXVECTOR3 pos, bool* pLand = NULL);
	D3DXVECTOR3 GetModelPos(MODEL model);
	D3DXVECTOR3 GetModelPos(MODEL model, D3DXVECTOR3 offset);
	D3DXVECTOR3	m_pos;			// 位置
	D3DXVECTOR3	m_rot;			// 向き
	D3DXVECTOR3	m_rotOld;		// 向き
	D3DXMATRIX m_mtxWorld;		// ワールドマトリックス
	CModel* m_apModel[MODEL_MAX];	// モデルのポインタ
	D3DXVECTOR3 m_aLumpVtxOffset[NUM_LAMPVTX];	// ランプの面計算
	STATE m_state;	// 状態
	float m_fAngle;	// 角度
	int m_nNumModel;		// モデル総数
	int m_nDispIdx;		// 表示管理
	bool m_bDisp;		// 表示管理
	static const char* m_apFilePath[MODEL_MAX];	// モデル名
};

#endif