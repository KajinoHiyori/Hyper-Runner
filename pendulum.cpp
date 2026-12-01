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
#define LAMP_POS	(D3DXVECTOR3(0.0f, -500.0f, 0.0f))	// ランプの位置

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
	m_apModel[MODEL_LIGHT] = CModel::Create(LAMP_POS, INIT_D3DVEC3, m_apFilePath[MODEL_LIGHT]);	// [02] 光	 

	// 親の設定
	m_apModel[MODEL_CORD]->SetParent(NULL);
	m_apModel[MODEL_LAMP]->SetParent(m_apModel[MODEL_CORD]);
	m_apModel[MODEL_LIGHT]->SetParent(m_apModel[MODEL_CORD]);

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