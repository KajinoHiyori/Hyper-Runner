//==========================================
// 
// シャッター処理[conveyor.h]
// Author : Kajino Hiyori
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "renderer.h"
#include "conveyor.h"
#include "texture.h"
#include "effect.h"
#include "manager.h"
#include "camera.h"
#include "polygon3D.h"
#include "input.h"
#include "debugproc.h"
#include "player.h"
#include "scene.h"
#include "game.h"
#include "stagemanager.h"
#include "field.h"

//=============================
// マクロ定義
//=============================
#define ROLLER_SPEED	(0.05f)		// ローラーの回転速度
#define RADIUS_ROLLER	(10.0f)		// 半径
#define LENGTH_ROLLER	(100.0f)	// 長さ
#define VTX_MAX			(D3DXVECTOR3(LENGTH_ROLLER, RADIUS_ROLLER, LENGTH_ROLLER))	// 最大サイズ
#define VTX_MIN			(D3DXVECTOR3(-LENGTH_ROLLER, -RADIUS_ROLLER, -LENGTH_ROLLER))	// 最小サイズ
#define ROLLER_SPACE	(20.0f)	// ローラー配置間隔
#define MODEL_NAME			("data\\MODEL\\conveyor\\conveyor.x")	// モデル名
#define ROLLER_POS(nCnt)	(D3DXVECTOR3(m_pos.x, m_pos.y, (nCnt - 5) * ROLLER_SPACE + ROLLER_SPACE * 0.5f + m_pos.z))	// モデル配置情報

//=============================
// 静的メンバ変数宣言
//=============================
int CConveyor::m_nNumAll = 0;

//=============================
// コンストラクタ
//=============================
CConveyor::CConveyor()
{
	m_pShadow = NULL;		// 影情報
	m_pos = INIT_D3DVEC3;	// 位置
	m_rot = INIT_D3DVEC3;	// 角度
	m_nDispIdx = -1;
	m_bDisp = false;		// 表示管理
	m_bDir = true;		// 回転方向[true : 加速 / false : 減速]
	m_fWidth = 0.0f;		// 横幅
	m_fDepth = 0.0f;		// 奥行き
	m_fHeight = 0.0f;		// 高さ
	for (int nCnt = 0; nCnt < NUM_ROLLER; nCnt++)
	{
		m_apRoller[nCnt] = NULL;
	}
	m_nNumAll++;
}

//=============================
// デストラクタ
//=============================
CConveyor::~CConveyor()
{

}

//=============================
// シャッター生成処理
//=============================
CConveyor* CConveyor::Create(D3DXVECTOR3 pos, bool bDir)
{
	CConveyor* pConveyor = NULL;

	if (pConveyor == NULL)
	{
		pConveyor = new CConveyor;	// インスタンス生成
		
		if (pConveyor != NULL)
		{ // インスタンス生成に成功
			// シャッターの初期化処理
			pConveyor->Init(pos, bDir);

			return pConveyor;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CConveyor::Init(D3DXVECTOR3 pos, bool bDir)
{
	m_pos = pos;
	m_bDir = bDir;
	m_fWidth = VTX_MAX.x - VTX_MIN.x;	// 横幅
	m_fHeight = VTX_MAX.y;	// 高さ
	m_fDepth = VTX_MAX.z - VTX_MIN.z;	// 奥行き

	// モデルの用意
	for (int nCntRoller = 0; nCntRoller < NUM_ROLLER; nCntRoller++)
	{
		m_apRoller[nCntRoller] = CModelX::Create(ROLLER_POS(nCntRoller), INIT_D3DVEC3, MODEL_NAME);
	}

	// オブジェクトにタイプを指定
	CObject::SetType(CObject::TYPE_CONVEYOR);

	// 影生成
	m_pShadow = CShadow::Create(CShadow::TYPE_SQUARE, m_pos, INIT_D3DVEC3, FIELD_WIDTH, m_fDepth);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CConveyor::Uninit(void)
{
	// 総数の減算
	m_nNumAll--;

	// モデルの終了処理
	for (int nCnt = 0; nCnt < NUM_ROLLER; nCnt++)
	{
		SAFE_UNINIT(m_apRoller[nCnt]);
	}
	m_pShadow = NULL;
}

//=============================
// 更新処理
//=============================
void CConveyor::Update(void)
{
	if (m_bDisp == false) return;

	// ローラーを回転
	RollerRotation();

	if (CManager::GetCamera()->GetPosV().z >= m_pos.z + m_fDepth)
	{ // カメラより奥に行ったら非表示
		Release();
	}

	if (m_pShadow == NULL) return;
	m_pShadow->SetPosition(m_pos);
}

//=============================
// 描画処理
//=============================
void CConveyor::Draw(void)
{
	if (m_bDisp == false) return;	// 非表示中は処理を無視

	// モデルの描画処理
	for (int nCnt = 0; nCnt < NUM_ROLLER; nCnt++)
	{
		if (m_apRoller[nCnt] == NULL) continue;
		m_apRoller[nCnt]->Draw();
	}
}

//=============================
// 行動範囲処理
//=============================
bool CConveyor::OnCollision(D3DXVECTOR3 pos, float fRadius)
{
	if (m_bDisp == false) return false;
	D3DXVECTOR3 posLocal = pos;
	// オブジェクト情報の獲得
	float fWidth = m_fWidth * 0.5f;
	float fDepth = m_fDepth * 0.5f;
	float fAngle = atan2f(fWidth, fDepth);
	float fLength = sqrtf(fWidth * fWidth + fDepth * fDepth);

	// 各頂点の座標計算
	D3DXVECTOR3 posLeftBack = INIT_D3DVEC3;		// モデル左奥の座標
	posLeftBack.x = m_pos.x - sinf(-m_rot.y + fAngle) * (fLength + fRadius);
	posLeftBack.y = 0.0f;
	posLeftBack.z = m_pos.z + cosf(-m_rot.y + fAngle) * (fLength + fRadius);
	D3DXVECTOR3 posRightBack = INIT_D3DVEC3;	// モデル右奥の座標
	posRightBack.x = m_pos.x + sinf(m_rot.y + fAngle) * (fLength + fRadius);
	posRightBack.y = 0.0f;
	posRightBack.z = m_pos.z + cosf(m_rot.y + fAngle) * (fLength + fRadius);
	D3DXVECTOR3 posLeftFront = INIT_D3DVEC3;	// モデル左手前の座標
	posLeftFront.x = m_pos.x - sinf(m_rot.y + fAngle) * (fLength + fRadius);
	posLeftFront.y = 0.0f;
	posLeftFront.z = m_pos.z - cosf(m_rot.y + fAngle) * (fLength + fRadius);
	D3DXVECTOR3 posRightFront = INIT_D3DVEC3;	// モデル右手前の座標
	posRightFront.x = m_pos.x + sinf(-m_rot.y + fAngle) * (fLength + fRadius);
	posRightFront.y = 0.0f;
	posRightFront.z = m_pos.z - cosf(-m_rot.y + fAngle) * (fLength + fRadius);

	CEffect::Create(posLeftBack, INIT_D3DVEC3, COLOR_CYAN, CEffect::TYPE_002, 2);
	CEffect::Create(posRightBack, INIT_D3DVEC3, COLOR_CYAN, CEffect::TYPE_002, 2);
	CEffect::Create(posLeftFront, INIT_D3DVEC3, COLOR_CYAN, CEffect::TYPE_002, 2);
	CEffect::Create(posRightFront, INIT_D3DVEC3, COLOR_CYAN, CEffect::TYPE_002, 2);

	D3DXVECTOR3 vecLineLBRB = posRightBack - posLeftBack;	// 左奥→右奥
	D3DXVec3Normalize(&vecLineLBRB, &vecLineLBRB);
	D3DXVECTOR3 vecLineRBRF = posRightFront - posRightBack;	// 右奥→右手前
	D3DXVec3Normalize(&vecLineRBRF, &vecLineRBRF);
	D3DXVECTOR3 vecLineRFLF = posLeftFront - posRightFront;	// 右手前→左手前
	D3DXVec3Normalize(&vecLineRFLF, &vecLineRFLF);
	D3DXVECTOR3 vecLineLFLB = posLeftBack - posLeftFront;	// 左手前→左奥
	D3DXVec3Normalize(&vecLineLFLB, &vecLineLFLB);

	// オブジェクトとの当たり判定[XZ]
	if ((CrossCollisionLeft(posLocal, posLeftBack, vecLineLBRB) == true)		// 左奥基準
		&& (CrossCollisionLeft(posLocal, posRightFront, vecLineRFLF) == true)	// 右手前基準
		&& (CrossCollisionLeft(posLocal, posLeftFront, vecLineLFLB) == true)	// 左手前基準
		&& (CrossCollisionLeft(posLocal, posRightBack, vecLineRBRF) == true))	// 右奥基準
	{ // オブジェクトにめり込んでいる
		return true;
	}
	return false;
}

//=============================
// 最大値取得
//=============================
D3DXVECTOR3 CConveyor::GetVtxMax(void)
{
	return VTX_MAX;
}

//=============================
// 最小値取得
//=============================
D3DXVECTOR3 CConveyor::GetVtxMin(void)
{
	return VTX_MIN;
}

//=============================
// 高度取得
//=============================
float CConveyor::GetHeight(D3DXVECTOR3 pos)
{
	return m_fHeight + m_pos.y;
}

//=============================
// 高度取得
//=============================
void CConveyor::RollerRotation(void)
{
	float fRotAdd = ROLLER_SPEED;
	if (m_bDir == false)
	{
		fRotAdd *= -1.0f;	// 回転方向を反転
	}

	for (int nCnt = 0; nCnt < NUM_ROLLER; nCnt++)
	{
		if (m_apRoller[nCnt] == NULL) continue;
		D3DXVECTOR3 rot = m_apRoller[nCnt]->GetRotation();
		rot.x += fRotAdd;
		rot.x = AngleNormalize(rot.x);
		m_apRoller[nCnt]->SetRotation(rot);
	}
}