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
#include "player.h"
#include "camera.h"

//=============================
// マクロ定義
//=============================
#define LAMP_POS	(D3DXVECTOR3(0.0f, -1000.0f, 0.0f))	// ランプの位置
#define SWING_FRAME	(90)	// 振り子の往復時間
#define SWING_ANDLE	(0.5f)	// 振り子の振れ幅
#define SWING_ADD	(0.025f)	// 振り子の加算値
#define SWING_ROT	(0.5f)	// 振り子の開始位置
#define PENDULUMSET		("PENDULUMSET")	// PENDULUMSET
#define END_PENDULUMSET	("END_PENDULUMSET")	// END_PENDULUMSET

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
	m_rot = INIT_D3DVEC3;
	m_rotOld = INIT_D3DVEC3;		// 向き
	memset(&m_apModel[0], NULL, sizeof m_apModel);	// モデルのポインタ
	m_nNumModel = 0;			// モデル総数
	for (int nCntVtx = 0; nCntVtx < NUM_LAMPVTX; nCntVtx++)
	{
		m_aLumpVtxOffset[nCntVtx] = INIT_D3DVEC3;	// ランプの各頂点情報
	}
	m_state = STATE_NONE;
	m_fAngle = 0.0f;	// 角度
	m_nDispIdx = -1;		// 表示管理
	m_bDisp = false;		// 表示管理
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
	m_fAngle = HALF_D3DXPI;
	m_pos = pos;
	m_rot = D3DXVECTOR3(SWING_ROT * sinf(m_fAngle), 0.0f, 0.0f);		// モデルの向き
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
	float fWidth = m_apModel[MODEL_LAMP]->GetVtxMax().x;
	float fDepth = m_apModel[MODEL_LAMP]->GetVtxMax().z;
	float fLength = sqrtf(fWidth * fWidth + fDepth * fDepth);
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
	if (m_bDisp == false) return;

	m_rotOld = m_rot;
	D3DXVECTOR3 posLump = GetModelPos(MODEL_LAMP);
	D3DXVECTOR3 vtxPos[NUM_LAMPVTX];	// 各頂点座標を格納
	for (int nCntVtx = 0; nCntVtx < NUM_LAMPVTX; nCntVtx++)
	{ // 初期化
		vtxPos[nCntVtx] = INIT_D3DVEC3;
	}

	for (int nCnt = 0; nCnt < NUM_LAMPVTX; nCnt++)
	{ // 各頂点の情報を設定
		vtxPos[nCnt] = GetModelPos(MODEL_LAMP, m_aLumpVtxOffset[nCnt]);
		CEffect::Create(vtxPos[nCnt], INIT_D3DVEC3, COLOR_RED, CEffect::TYPE_000, 2);
	}

	if (m_state == STATE_NONE) return;	// 待機中は早期リターン
	m_fAngle += SWING_ADD;
	m_fAngle = AngleNormalize(m_fAngle);
	m_rot.x = SWING_ROT * sinf(m_fAngle);
	if (m_rot.x >= m_rotOld.x && m_state == STATE_BACK)
	{
		m_state = STATE_FRONT;
	}

	if (CManager::GetCamera()->GetPosV().z >= m_pos.z + LENGTH_PENDULUM)
	{ // 自身を破棄
		Release();
	}

	CManager::GetDebugProc()->Print("CPendulum m_fAngle %f\n", m_fAngle);
	CManager::GetDebugProc()->Print("CPendulum m_rot.x %f\n", m_rot.x);
}

//=============================
// 描画処理
//=============================
void CPendulum::Draw(void)
{
	if (m_bDisp == false) return;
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

#define LAMP_RADIUS		(60.0f)	// ランプの判定範囲
//=============================
// 当たり判定処理
//=============================
bool CPendulum::Collision(D3DXVECTOR3* pPos, D3DXVECTOR3* pRot, D3DXVECTOR3 posOld, CPlayer* pPlayer)
{
	if (m_bDisp == false) return false;
	D3DXVECTOR3 pos = *pPos;
	D3DXVECTOR3 rot = *pRot;
	D3DXVECTOR3 posLamp = GetModelPos(MODEL_LAMP);
	float fLength = sqrtf((posLamp.x - pos.x) * (posLamp.x - pos.x) + (posLamp.z - pos.z) * (posLamp.z - pos.z));
	bool bLand = false;
	bool bLandOld = false;
	float fHeight = GetHeight(pos, &bLand);
	float fHeightOld = GetHeight(posOld, &bLandOld);
	float fRotX = m_fAngle + HALF_D3DXPI;
	fRotX = AngleNormalize(fRotX);
	CPlayer::MOVESTATE moveState = pPlayer->GetMoveState();

	if (moveState == CPlayer::MOVESTATE_PENDULUM)
	{
		pos.x = sinf(fRotX) * LAMP_RADIUS + posLamp.x;
		pos.z = cosf(fRotX) * LAMP_RADIUS + posLamp.z;
		pos.y = GetHeight(pos);
		*pPos = pos;
		rot.x = -m_rot.x;
		*pRot = rot;
		return true;
	}
	if (fLength <= LAMP_RADIUS && pos.y < posOld.y && bLand == true && fHeightOld >= fHeight && bLandOld == false)
	{
		pPlayer->SetMoveState(CPlayer::MOVESTATE_PENDULUM);
		if (posOld.y >= pos.y && fHeight >= pos.y)
		{
			pos.y = fHeight;
			*pPos = pos;
		}
		if (m_state == STATE_NONE)
		{
			m_state = STATE_BACK;
		}
		return true;
	}

	return false;
}

//=============================
// ランプの面の判定処理
//=============================
float CPendulum::GetHeight(D3DXVECTOR3 pos, bool* pLand)
{
	// デバッグ情報
	CDebugProc* pDebugProc = CManager::GetDebugProc();
	float fHeight = 0.0f;			// 返り値
	D3DXVECTOR3 posLump = GetModelPos(MODEL_LAMP);
	D3DXVECTOR3 vecToPos[NUM_LAMPVTX];	// 対象物へのベクトル
	D3DXVECTOR3 vtxPos[NUM_LAMPVTX];	// 各頂点座標を格納
	D3DXVECTOR3 vtxNor[NUM_LAMPVTX];	// 各法線情報を格納
	for (int nCntVtx = 0; nCntVtx < NUM_LAMPVTX; nCntVtx++)
	{ // 初期化
		vecToPos[nCntVtx] = INIT_D3DVEC3;
		vtxPos[nCntVtx] = INIT_D3DVEC3;
		vtxNor[nCntVtx] = INIT_D3DVEC3;
	}

	for (int nCnt = 0; nCnt < NUM_LAMPVTX; nCnt++)
	{ // 各頂点の情報を設定
		vtxPos[nCnt] = GetModelPos(MODEL_LAMP, m_aLumpVtxOffset[nCnt]);
	}

	// 法線情報を設定
	D3DXVec3Cross(&vtxNor[2], &vtxPos[0], &vtxPos[3]);
	D3DXVec3Normalize(&vtxNor[2], &vtxNor[2]);
	D3DXVec3Cross(&vtxNor[1], &vtxPos[3], &vtxPos[0]);
	D3DXVec3Normalize(&vtxNor[1], &vtxNor[1]);
	vtxNor[0] = (vtxNor[1] + vtxNor[2]) / 2.0f;
	D3DXVec3Normalize(&vtxNor[0], &vtxNor[0]);
	vtxNor[3] = (vtxNor[1] + vtxNor[2]) / 2.0f;
	D3DXVec3Normalize(&vtxNor[3], &vtxNor[3]);

	for (int nCntVtx = 0; nCntVtx < NUM_LAMPVTX; nCntVtx++)
	{
		vecToPos[nCntVtx] = pos - vtxPos[nCntVtx];	// 各頂点から対象物へのベクトルを格納
	}

	// 三角形判定△
	D3DXVECTOR3 vecLine0 = vecToPos[0 + 2] - vecToPos[0];
	D3DXVECTOR3 vecLine1 = vecToPos[0 + 2 + 1] - vecToPos[0 + 2];
	D3DXVECTOR3 vecLine2 = vecToPos[0] - vecToPos[0 + 2 + 1];

	if ((vecLine0.z * vecToPos[0].x) - (vecLine0.x * vecToPos[0].z) <= 0.0f
		&& (vecLine1.z * vecToPos[0 + 2].x) - (vecLine1.x * vecToPos[0 + 2].z) <= 0.0f
		&& (vecLine2.z * vecToPos[0 + 2 + 1].x) - (vecLine2.x * vecToPos[0 + 2 + 1].z) <= 0.0f)
	{ // 対象物がポリゴン上にある
		D3DXVECTOR3 nor;	// 面の法線を格納
		D3DXVECTOR3 vec1 = vtxPos[0] - vtxPos[0 + 2];
		D3DXVECTOR3 vec2 = vtxPos[0 + 2 + 1] - vtxPos[0 + 2];
		D3DXVec3Cross(&nor, &vec1, &vec2);
		D3DXVec3Normalize(&nor, &nor);

		if (vtxNor[0 + 2].y != 0.0f)
		{ // 法線yが0.0fでない場合[0割り対策]
			fHeight = ((-(pos.x - vtxPos[0 + 2].x) * nor.x - (pos.z - vtxPos[0 + 2].z) * nor.z) / nor.y) + vtxPos[0 + 2].y;
			pDebugProc->Print("Pendulum2 %f\n", fHeight);
			if (pLand != NULL && pos.y <= fHeight)
			{
				*pLand = true;
			}
			return fHeight;
		}
	}

	// 逆三角形判定▽
	vecLine0 = vecToPos[0 + 1] - vecToPos[0];
	vecLine1 = vecToPos[0 + 2 + 1] - vecToPos[0 + 1];
	vecLine2 = vecToPos[0] - vecToPos[0 + 2 + 1];

	if ((vecLine0.z * vecToPos[0].x) - (vecLine0.x * vecToPos[0].z) >= 0.0f
		&& (vecLine1.z * vecToPos[0 + 1].x) - (vecLine1.x * vecToPos[0 + 1].z) >= 0.0f
		&& (vecLine2.z * vecToPos[0 + 2 + 1].x) - (vecLine2.x * vecToPos[0 + 2 + 1].z) >= 0.0f)
	{ // 対象物がポリゴン上にある
		D3DXVECTOR3 nor;	// 面の法線を格納
		D3DXVECTOR3 vec1 = vtxPos[0 + 2 + 1] - vtxPos[0 + 1];
		D3DXVECTOR3 vec2 = vtxPos[0] - vtxPos[0 + 1];
		D3DXVec3Cross(&nor, &vec1, &vec2);
		D3DXVec3Normalize(&nor, &nor);

		if (vtxNor[0 + 1].y != 0.0f)
		{ // 法線yが0.0fでない場合[0割り対策]
			fHeight = ((-(pos.x - vtxPos[0 + 1].x) * nor.x - (pos.z - vtxPos[0 + 1].z) * nor.z) / nor.y) + vtxPos[0 + 1].y;
			pDebugProc->Print("Pendulum1 %f\n", fHeight);
			if (pLand != NULL && pos.y <= fHeight)
			{
				*pLand = true;
			}
			return fHeight;
		}
	}
	if (pLand != NULL)
	{
		*pLand = false;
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

//=============================
// 振り子配置情報読み取り
//=============================
HRESULT CPendulum::LoadSetting(const char* pFileName)
{
	// スクリプト読み込み処理インスタンス生成
	CLoadScripts* pLoadScripts = NULL;
	pLoadScripts = new CLoadScripts;

	bool bLoadEnd = false;		// 読み込み終了フラグ
	char aString[MAX_STRING];		// ローカルで文字列を格納
	char aStringCopy[MAX_STRING];	// ローカルで文字列を格納[コピー]
	char aFileName[MAX_STRING];	// ローカルで文字列を格納[コピー]
	memset(&aFileName[0], 0, sizeof aFileName);
	D3DXVECTOR3 pos;	// 位置
	D3DXVECTOR3 rot;	// 向き
	int nType = 0;	// 種類
	bool bGravity = true;	// 重力

	// ファイルを開く
	FILE* pFile = fopen(pFileName, "r");

	if (pFile == NULL)
	{ // 読み込みに失敗
		return E_FAIL;
	}

	do
	{ // 文字列のクリア
		memset(&aString[0], 0, sizeof aString);
		memset(&aStringCopy[0], 0, sizeof aStringCopy);

		// 読み込んだ行の文字列判定
		fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
		pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

		if (strstr(&aStringCopy[0], PENDULUMSET) != NULL)
		{ // PENDULUMSETを読み込んだ
			while (1)
			{
				// 文字列のクリア
				memset(&aString[0], 0, sizeof aString);
				memset(&aStringCopy[0], 0, sizeof aStringCopy);

				// 読み込んだ行の文字列判定
				fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
				pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

				if (strstr(&aStringCopy[0], POS) != NULL)
				{ // POSを読み込んだ
					pos = pLoadScripts->LoadVector3(&aStringCopy[0]);
					CPendulum::Create(pos);
				}
				if (strstr(&aStringCopy[0], END_PENDULUMSET) != NULL)
				{ // END_PENDULUMSETを読み込んだ
					bLoadEnd = true;
					break;
				}
			}
		}
	} while (bLoadEnd == false);

	// ファイルを閉じる
	fclose(pFile);

	// スクリプト破棄
	SAFE_DELETE_SINGULAR(pLoadScripts);

	return S_OK;
}