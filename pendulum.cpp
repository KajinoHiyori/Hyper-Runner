//========================================================
// 
// Pendulum処理[pendulum.cpp]
// Author : Kajino Hiyori
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "pendulum.h"
#include "color.h"
#include "debugproc.h"
#include "renderer.h"
#include "manager.h"
#include "texture.h"
#include "model.h"
#include "shadowST.h"
#include "sound.h"
#include "block.h"
#include "effect.h"
#include "input.h"

//=============================
// マクロ定義
//=============================
#define LAMP_POS	(D3DXVECTOR3(0.0f, -1000.0f, 0.0f))	// ランプの位置

//=============================
// 静的メンバ変数宣言
//=============================
const char* CPendulum::m_apFilePath[CPendulum::MODEL_MAX] =
{
	"data\\MODEL\\pendulum\\pendulum000.x",	// [00] コード
	"data\\MODEL\\pendulum\\pendulum001.x",	// [01] ランプ
	"data\\MODEL\\pendulum\\pendulum002.x",	// [02] 光	 
};

//=============================
// コンストラクタ
//=============================
CPendulum::CPendulum(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	m_pos = INIT_D3DVEC3;		// モデルの位置
	m_move = INIT_D3DVEC3;		// モデルの移動量
	m_rot = INIT_D3DVEC3;		// モデルの向き
	memset(&m_apModel[0], NULL, sizeof m_apModel);	// モデルのポインタ
	m_nNumModel = 0;			// モデル総数
	m_fSpeed = 0.0f;	// 速度
	for (int nCntVtx = 0; nCntVtx < NUM_LAMPVTX; nCntVtx++)
	{
		m_aLumpVtxOffset[nCntVtx] = INIT_D3DVEC3;	// ランプの各頂点情報
	}
}

//=============================
// デストラクタ
//=============================
CPendulum::~CPendulum()
{

}

//=============================
// Pendulum生成処理
//=============================
CPendulum* CPendulum::Create(D3DXVECTOR3 pos)
{
	CPendulum* pPendulum = NULL;	// オブジェクトへのポインタを用意
	if (pPendulum == NULL)
	{ // NULLが設定できている場合
		pPendulum = new CPendulum;
		if (pPendulum != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pPendulum->Init(pos);

			// 種類設定
			pPendulum->SetType(TYPE_PENDULUM);

			return pPendulum;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CPendulum::Init(D3DXVECTOR3 pos)
{
	// 初期化
	m_pos = pos;
	m_fSpeed = 0.0f;
	m_move = D3DXVECTOR3(0.0f, 0.0f, m_fSpeed);
	m_rot = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	m_nNumModel = MODEL_MAX;
	// モデルの用意
	m_apModel[MODEL_CORD] = CModel::Create(INIT_D3DVEC3, INIT_D3DVEC3, m_apFilePath[MODEL_CORD]);	// [00] コード
	m_apModel[MODEL_LAMP] = CModel::Create(LAMP_POS, INIT_D3DVEC3, m_apFilePath[MODEL_LAMP]);	// [01] ランプ
	m_apModel[MODEL_LIGHT] = CModel::Create(INIT_D3DVEC3, INIT_D3DVEC3, m_apFilePath[MODEL_LIGHT]);	// [02] 光	 

	// 親の設定
	m_apModel[MODEL_CORD]->SetParent(NULL);
	m_apModel[MODEL_LAMP]->SetParent(m_apModel[MODEL_CORD]);
	m_apModel[MODEL_LIGHT]->SetParent(m_apModel[MODEL_LAMP]);

	// ランプの面情報を設定
	
	// 対角線の長さを算出
	float fWidth = m_apModel[MODEL_LAMP]->GetVtxMax().x;
	float fDepth = m_apModel[MODEL_LAMP]->GetVtxMax().z;

	float fLength = sqrtf(fWidth * fWidth + fDepth * fDepth);
	// 対角線の角度を算出
	float fAngle = atan2f(fWidth, fWidth);
	m_aLumpVtxOffset[0].x = -sinf(fAngle - m_rot.z) * fLength;
	m_aLumpVtxOffset[0].y = 0.0f;
	m_aLumpVtxOffset[0].z = -cosf(fAngle - m_rot.z) * fLength;
	m_aLumpVtxOffset[1].x = sinf(fAngle + m_rot.z) * fLength;
	m_aLumpVtxOffset[1].y = 0.0f;
	m_aLumpVtxOffset[1].z = -cosf(fAngle + m_rot.z) * fLength;
	m_aLumpVtxOffset[2].x = -sinf(fAngle + m_rot.z) * fLength;
	m_aLumpVtxOffset[2].y = 0.0f;
	m_aLumpVtxOffset[2].z = cosf(fAngle + m_rot.z) * fLength;
	m_aLumpVtxOffset[3].x = sinf(fAngle - m_rot.z) * fLength;
	m_aLumpVtxOffset[3].y = 0.0f;
	m_aLumpVtxOffset[3].z = cosf(fAngle - m_rot.z) * fLength;

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CPendulum::Uninit(void)
{
	// モデルの終了処理
	for (int nCntModel = 0; nCntModel < m_nNumModel; nCntModel++)
	{
		SAFE_UNINIT(m_apModel[nCntModel]);
	}
}

//=============================
// 更新処理
//=============================
void CPendulum::Update(void)
{
	CInputKeyboard* pK = CManager::GetInputKeyboard();
	if (pK->GetPress(DIK_P) == true)
	{
		m_rot.x += 0.05f;
	}
	if (pK->GetPress(DIK_K))
	{
		m_pos.z -= 10.0f;
	}
	if (pK->GetPress(DIK_I))
	{
		m_pos.z += 10.0f;
	}
	if (pK->GetPress(DIK_J))
	{
		m_pos.x -= 10.0f;
	}
	if (pK->GetPress(DIK_L))
	{
		m_pos.x += 10.0f;
	}

	GetHeight(INIT_D3DVEC3);
}

//=============================
// 描画処理
//=============================
void CPendulum::Draw(void)
{
	// デバイスの取得
	CRenderer* pRenderer = CManager::GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	D3DXMATRIX mtxRot, mtxTrans;	// 計算用マトリックス
	D3DXMATRIX mtxGauge;	// ゲージ用マトリックス

	// ワールドマトリックスの初期化(デフォルトの値にする)
	D3DXMatrixIdentity(&m_mtxWorld);

	// 向きを反映
	D3DXMatrixRotationYawPitchRoll(&mtxRot, m_rot.y, m_rot.x, m_rot.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxRot);

	// 位置を反映
	D3DXMatrixTranslation(&mtxTrans, m_pos.x, m_pos.y, m_pos.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxTrans);

	// ワールドマトリックスの設定
	pDevice->SetTransform(D3DTS_WORLD, &m_mtxWorld);

	// モデルごとに描画
	for (int nCntModel = 0; nCntModel < m_nNumModel; nCntModel++)
	{
		if (m_apModel[nCntModel] == NULL)continue;
		if (nCntModel == MODEL_LIGHT)
		{ // 加算合成に設定
			// アルファブレンディングを加算合成に設定
			pDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
			pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
			pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);

			// アルファテストを有効にする
			pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);	// アルファテストを有効にする
			pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);	// 比較方法を設定(基準値より大きい場合描画)
			pDevice->SetRenderState(D3DRS_ALPHAREF, 0);	// アルファテストの参照値を設定(この場合、0より大きい場合は描画)
		}

		// 使用されていた場合、モデルを描画
		m_apModel[nCntModel]->Draw();
		
		if (nCntModel == MODEL_LIGHT)
		{ // 加算合成に設定
			// アルファブレンディングを元に戻す
			pDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
			pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
			pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);

			// アルファブレンディングを元に戻す
			pDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
			pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
			pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
		}
	}
}

#define LAMP_RADIUS	(100.0f)	// ランプの判定範囲
//=============================
// 当たり判定処理
//=============================
bool CPendulum::Collision(D3DXVECTOR3* pPos, D3DXVECTOR3 posOld)
{
	D3DXVECTOR3 pos = *pPos;
	float fLength = sqrtf((m_pos.x - pos.x) * (m_pos.x - pos.x) + (m_pos.z - pos.z) * (m_pos.z - pos.z));
	float fLengthY = m_pos.y;
	if (fLength <= LAMP_RADIUS && fLengthY <= 0.0f)
	{
		GetHeight(pos);
		return true;
	}

	return false;
}

//=============================
// ランプの面の判定処理
//=============================
float CPendulum::GetHeight(D3DXVECTOR3 pos)
{
	// デバッグ情報
	CDebugProc* pDebugProc = CManager::GetDebugProc();

	float fHeight = 0.0f;			// 返り値
	D3DXVECTOR3 vecToPos[NUM_LAMPVTX];	// 対象物へのベクトル
	D3DXVECTOR3 vecLine0, vecLine1, vecLine2;	// 三角形の範囲指定
	D3DXVECTOR3 vtxPos[NUM_LAMPVTX];	// 各頂点座標を格納
	D3DXVECTOR3 posLump = GetModelPos(MODEL_LAMP);

	CEffect::Create(posLump, INIT_D3DVEC3, COLOR_RED, CEffect::TYPE_000, 2);
	pDebugProc->Print("posLump (%f,%f, %f)\n", posLump.x, posLump.y, posLump.z);

	for (int nCnt = 0; nCnt < NUM_LAMPVTX; nCnt++)
	{ // 各頂点の情報を設定
		vtxPos[nCnt] = GetModelPos(MODEL_LAMP, m_aLumpVtxOffset[nCnt]);
		CEffect::Create(vtxPos[nCnt], INIT_D3DVEC3, COLOR_MAGENTA, CEffect::TYPE_001, 2);
	}

	for (int nCntVtx = 0; nCntVtx < NUM_LAMPVTX; nCntVtx++)
	{
		vecToPos[nCntVtx] = pos - vtxPos[nCntVtx];	// 各頂点から対象物へのベクトルを格納
	}

	

	return fHeight;
}

//=============================
// モデルの座標取得
//=============================
D3DXVECTOR3 CPendulum::GetModelPos(MODEL model)
{
	// デバイスの取得
	CRenderer* pRenderer = CManager::GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	D3DXMATRIX matrix;
	D3DXMATRIX mtxRot, mtxTrans;	// 計算用マトリックス

	// ワールドマトリックスの初期化(デフォルトの値にする)
	D3DXMatrixIdentity(&matrix);
	D3DXMatrixIdentity(&m_mtxWorld);

	// 向きを反映
	D3DXMatrixRotationYawPitchRoll(&mtxRot, m_rot.y, m_rot.x, m_rot.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxRot);

	// 位置を反映
	D3DXMatrixTranslation(&mtxTrans, m_pos.x, m_pos.y, m_pos.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxTrans);

	// ワールドマトリックスの設定
	pDevice->SetTransform(D3DTS_WORLD, &m_mtxWorld);

	// モデルごとに描画
	for (int nCntModel = 0; nCntModel < m_nNumModel; nCntModel++)
	{
		if (m_apModel[nCntModel] == NULL)continue;
		
		if (nCntModel == model)
		{ // マトリックス取得
			// モデルのマトリックス取得
			matrix = m_apModel[nCntModel]->GetMtxToPos();
			D3DXVECTOR3 pos = INIT_D3DVEC3;
			D3DXVECTOR3 pos1 = INIT_D3DVEC3;
			D3DXVec3TransformCoord(&pos, &pos1, &matrix);
			return pos;
		}
	}

	return INIT_D3DVEC3;
}

//=============================
// モデルの座標取得
// 追加でオフセットを指定
//=============================
D3DXVECTOR3 CPendulum::GetModelPos(MODEL model, D3DXVECTOR3 offset)
{
	// デバイスの取得
	CRenderer* pRenderer = CManager::GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	D3DXMATRIX matrix;
	D3DXMATRIX mtxRot, mtxTrans;	// 計算用マトリックス

	// ワールドマトリックスの初期化(デフォルトの値にする)
	D3DXMatrixIdentity(&matrix);
	D3DXMatrixIdentity(&m_mtxWorld);

	// 向きを反映
	D3DXMatrixRotationYawPitchRoll(&mtxRot, m_rot.y, m_rot.x, m_rot.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxRot);

	// 位置を反映
	D3DXMatrixTranslation(&mtxTrans, m_pos.x, m_pos.y, m_pos.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxTrans);

	// ワールドマトリックスの設定
	pDevice->SetTransform(D3DTS_WORLD, &m_mtxWorld);

	// モデルごとに描画
	for (int nCntModel = 0; nCntModel < m_nNumModel; nCntModel++)
	{
		if (m_apModel[nCntModel] == NULL)continue;

		if (nCntModel == model)
		{ // マトリックス取得
			// モデルのマトリックス取得
			matrix = m_apModel[nCntModel]->GetMtxToPos();
			D3DXVECTOR3 pos = INIT_D3DVEC3;
			D3DXVec3TransformCoord(&pos, &offset, &matrix);
			return pos;
		}
	}

	return INIT_D3DVEC3;
}