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

//=============================
// マクロ定義
//=============================
#define WALL_POSX		(670.0f)	// 壁の生成位置
#define WALL_WIDTH		(2500.0f)	// 壁の横幅
#define WALL_HEIGHT		(1500.0f)	// 壁の高度
#define TOPWALL_POSY	(650.0f)	// 壁の生成位置
#define TOPWALL_WIDTH	(WALL_POSX)	// 壁の横幅
#define TOPWALL_HEIGHT	(WALL_HEIGHT - TOPWALL_POSY)	// 壁の高度
#define FLICKER			(1.0f)		// ちらつき軽減
#define CONVEYOR_UP		(5.0f)		// シャッター上昇値
#define CONVEYOR_OPEN	(650.0f)	// シャッター開放値
#define UP_START		(3000.0f)	// シャッター上昇開始位置
#define VTX_MAX			(D3DXVECTOR3(1000.0f, 50.0f, 50.0f))	// 最大サイズ
#define VTX_MIN			(D3DXVECTOR3(-1000.0f, -50.0f, -50.0f))	// 最小サイズ
#define ROLLER_SPACE	(20.0f)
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
	m_pos = INIT_D3DVEC3;	// 位置
	m_rot = INIT_D3DVEC3;	// 角度
	m_nDispIdx = -1;
	m_bDisp = false;		// 表示管理
	m_bDir = true;		// 回転方向[true : 加速 / false : 減速]
	m_fWidth = 0.0f;		// 横幅
	m_fDepth = 0.0f;		// 奥行き
	m_fLength = 0.0f;	// 対角線の長さ
	m_fAngle = 0.0f;		// 対角線の角度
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
CConveyor* CConveyor::Create(D3DXVECTOR3 pos)
{
	CConveyor* pConveyor = NULL;

	if (pConveyor == NULL)
	{
		pConveyor = new CConveyor;	// インスタンス生成
		
		if (pConveyor != NULL)
		{ // インスタンス生成に成功
			// シャッターの初期化処理
			pConveyor->Init(pos);

			return pConveyor;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CConveyor::Init(D3DXVECTOR3 pos)
{
	m_pos = pos;
	m_fWidth = VTX_MAX.x - VTX_MIN.x;	// 横幅
	m_fDepth = VTX_MAX.z - VTX_MIN.z;	// 奥行き
	m_fLength = sqrtf(m_fWidth * m_fWidth + m_fDepth * m_fDepth) * 0.5f;	// 対角線の長さ
	m_fAngle = atan2f(m_fWidth, m_fDepth);				// 対角線の長さ

	// モデルの用意
	for (int nCntRoller = 0; nCntRoller < NUM_ROLLER; nCntRoller++)
	{
		m_apRoller[nCntRoller] = CModelX::Create(ROLLER_POS(nCntRoller), INIT_D3DVEC3, MODEL_NAME);
	}

	// オブジェクトにタイプを指定
	CObject::SetType(CObject::TYPE_CONVEYOR);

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
}

//=============================
// 更新処理
//=============================
void CConveyor::Update(void)
{
	if (m_bDisp == false) return;

	if (CManager::GetCamera()->GetPosV().z >= m_pos.z + m_fDepth)
	{ // カメラより奥に行ったら非表示
		Release();
	}

	CEffect::Create(m_pos, INIT_D3DVEC3, COLOR_RED, CEffect::TYPE_000, 2);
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
// 当たり判定[XZ]
//=============================
bool CConveyor::Collision(D3DXVECTOR3* pPos, D3DXVECTOR3 posOld, float fRadius, float fMargin)
{
	D3DXVECTOR3 posLocal = *pPos;
	D3DXVECTOR3 posLocal1 = *pPos;

	bool bCollision = false;	// 衝突判定

	// オブジェクト情報の獲得
	D3DXVECTOR3 posObj = m_pos;	// 位置
	D3DXVECTOR3 rotObj = m_rot;	// 向き
	D3DXVECTOR3 vtxMin = VTX_MAX;		// 最小値
	D3DXVECTOR3 vtxMax = VTX_MIN;		// 最大値

	// 各頂点の座標計算
	D3DXVECTOR3 posLeftBack = INIT_D3DVEC3;		// モデル左奥の座標
	posLeftBack.x = posObj.x - sinf(-rotObj.y + m_fAngle) * (m_fLength + fRadius);
	posLeftBack.y = 0.0f;
	posLeftBack.z = posObj.z + cosf(-rotObj.y + m_fAngle) * (m_fLength + fRadius);

	D3DXVECTOR3 posRightBack = INIT_D3DVEC3;	// モデル右奥の座標
	posRightBack.x = posObj.x + sinf(rotObj.y + m_fAngle) * (m_fLength + fRadius);
	posRightBack.y = 0.0f;
	posRightBack.z = posObj.z + cosf(rotObj.y + m_fAngle) * (m_fLength + fRadius);

	D3DXVECTOR3 posLeftFront = INIT_D3DVEC3;	// モデル左手前の座標
	posLeftFront.x = posObj.x - sinf(rotObj.y + m_fAngle) * (m_fLength + fRadius);
	posLeftFront.y = 0.0f;
	posLeftFront.z = posObj.z - cosf(rotObj.y + m_fAngle) * (m_fLength + fRadius);

	D3DXVECTOR3 posRightFront = INIT_D3DVEC3;	// モデル右手前の座標
	posRightFront.x = posObj.x + sinf(-rotObj.y + m_fAngle) * (m_fLength + fRadius);
	posRightFront.y = 0.0f;
	posRightFront.z = posObj.z - cosf(-rotObj.y + m_fAngle) * (m_fLength + fRadius);

	D3DXVECTOR3 vecLineLBRB = posRightBack - posLeftBack;	// 左奥→右奥
	D3DXVec3Normalize(&vecLineLBRB, &vecLineLBRB);
	D3DXVECTOR3 vecLineRBRF = posRightFront - posRightBack;	// 右奥→右手前
	D3DXVec3Normalize(&vecLineRBRF, &vecLineRBRF);
	D3DXVECTOR3 vecLineRFLF = posLeftFront - posRightFront;	// 右手前→左手前
	D3DXVec3Normalize(&vecLineRFLF, &vecLineRFLF);
	D3DXVECTOR3 vecLineLFLB = posLeftBack - posLeftFront;	// 左手前→左奥
	D3DXVec3Normalize(&vecLineLFLB, &vecLineLFLB);

	D3DXVECTOR3 vecMove = posLocal - posOld;	// 移動ベクトル
	D3DXVec3Normalize(&vecMove, &vecMove);
	D3DXVECTOR3 vecToPos = INIT_D3DVEC3;		// 対象ベクトル
	float fRate = 0.0f;	// 全体比率
	float fAllArea = 0.0f;	// 全体面積
	float fRateArea = 0.0f;	// 比率面積
	D3DXVECTOR3 posSet = INIT_D3DVEC3;

	// オブジェクトとの当たり判定[XZ]
	if ((CrossCollisionLeft(posLocal, posLeftBack, vecLineLBRB) == true)		// 左奥基準
		&& (CrossCollisionLeft(posLocal, posRightFront, vecLineRFLF) == true)	// 右手前基準
		&& (CrossCollisionLeft(posLocal, posLeftFront, vecLineLFLB) == true)	// 左手前基準
		&& (CrossCollisionLeft(posLocal, posRightBack, vecLineRBRF) == true))	// 右奥基準
	{ // どこから侵入したかの判定
		if (CrossCollisionLeft(posOld, posLeftBack, vecLineLBRB) == false)
		{ // 左奥から侵入
			vecToPos = posLocal - posLeftBack;	// 対象ベクトル
			fAllArea = (vecLineLBRB.z * vecMove.x) - (vecLineLBRB.x * vecMove.z);	// 全体面積
			fRateArea = (vecToPos.z * vecMove.x) - (vecToPos.x * vecMove.z);	// 比率面積
			fRate = fRateArea / fAllArea;	// 比率を求める

			// 余白分を含めて計算
			posLeftBack.x = posObj.x - sinf(-rotObj.y + m_fAngle) * (m_fLength + fRadius + fMargin);
			posLeftBack.y = 0.0f;
			posLeftBack.z = posObj.z + cosf(-rotObj.y + m_fAngle) * (m_fLength + fRadius + fMargin);

			// 位置更新
			posLocal.x = vecLineLBRB.x * fRate + posLeftBack.x;
			posLocal.z = vecLineLBRB.z * fRate + posLeftBack.z;
		}
		else if (CrossCollisionLeft(posOld, posRightBack, vecLineRBRF) == false)
		{ // 右奥から侵入
			vecToPos = posLocal - posRightBack;	// 対象ベクトル
			fAllArea = (vecLineRBRF.z * vecMove.x) - (vecLineRBRF.x * vecMove.z);	// 全体面積
			fRateArea = (vecToPos.z * vecMove.x) - (vecToPos.x * vecMove.z);	// 比率面積
			fRate = fRateArea / fAllArea;	// 比率を求める

			// 余白分を含めて計算
			posRightBack.x = posObj.x + sinf(rotObj.y + m_fAngle) * (m_fLength + fRadius + fMargin);
			posRightBack.y = 0.0f;
			posRightBack.z = posObj.z + cosf(rotObj.y + m_fAngle) * (m_fLength + fRadius + fMargin);

			// 位置更新
			posLocal.x = vecLineRBRF.x * fRate + posRightBack.x;
			posLocal.z = vecLineRBRF.z * fRate + posRightBack.z;
		}
		else if (CrossCollisionLeft(posOld, posLeftFront, vecLineLFLB) == false)
		{ // 左手前から侵入
			vecToPos = posLocal - posLeftFront;	// 対象ベクトル
			fAllArea = (vecLineLFLB.z * vecMove.x) - (vecLineLFLB.x * vecMove.z);	// 全体面積
			fRateArea = (vecToPos.z * vecMove.x) - (vecToPos.x * vecMove.z);	// 比率面積
			fRate = fRateArea / fAllArea;	// 比率を求める

			// 余白分を含めて計算
			posLeftFront.x = posObj.x - sinf(rotObj.y + m_fAngle) * (m_fLength + fRadius + fMargin);
			posLeftFront.y = 0.0f;
			posLeftFront.z = posObj.z - cosf(rotObj.y + m_fAngle) * (m_fLength + fRadius + fMargin);

			// 位置更新
			posLocal.x = vecLineLFLB.x * fRate + posLeftFront.x;
			posLocal.z = vecLineLFLB.z * fRate + posLeftFront.z;
		}
		else if (CrossCollisionLeft(posOld, posRightFront, vecLineRFLF) == false)
		{ // 右手前から侵入
			vecToPos = posLocal - posRightFront;	// 対象ベクトル
			fAllArea = (vecLineRFLF.z * vecMove.x) - (vecLineRFLF.x * vecMove.z);	// 全体面積
			fRateArea = (vecToPos.z * vecMove.x) - (vecToPos.x * vecMove.z);	// 比率面積
			fRate = fRateArea / fAllArea;	// 比率を求める

			// 余白分を含めて計算
			posRightFront.x = posObj.x + sinf(-rotObj.y + m_fAngle) * (m_fLength + fRadius + fMargin);
			posRightFront.y = 0.0f;
			posRightFront.z = posObj.z - cosf(-rotObj.y + m_fAngle) * (m_fLength + fRadius + fMargin);

			// 位置更新
			posLocal.x = vecLineRFLF.x * fRate + posRightFront.x;
			posLocal.z = vecLineRFLF.z * fRate + posRightFront.z;
		}
		bCollision = true;
		*pPos = posLocal;
		return bCollision;
	}
	return false;
}

//=============================
// 当たり判定[Y]
//=============================
bool CConveyor::CollisionHeight(D3DXVECTOR3 pos, D3DXVECTOR3 posOld, float fHeight, float fMargin, bool bCollision)
{
	D3DXVECTOR3 posBlock = m_pos;
	D3DXVECTOR3 vtxMax = VTX_MAX;
	D3DXVECTOR3 vtxMin = VTX_MIN;
	if (posOld.y < pos.y || pos.y <= posBlock.y)return false;

	// 上端より下 && 上端より上に頭が出ている
	if (posBlock.y + vtxMax.y >= pos.y && posBlock.y + vtxMax.y < pos.y + fHeight)
	{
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