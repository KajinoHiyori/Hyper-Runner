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

//=============================
// マクロ定義
//=============================
#define NUM_DIVMOTION	(7)		// 分割時のモデル数
#define BLEND_FRAME		(10)	// ブレンドモーションのフレーム数
#define SHADOW_RADIUS	(2.0f)	// 影の拡大率
#define SPEED			(3.0f)	// 移動速度
#define JUMP			(30.0f)	// ジャンプ
#define CHANGE_X		(50.0f)	// X方向切り替え
#define RADIUS			(15.0f)		// 半径
#define HEIGHT			(117.0f)	// 身長
#define FOOT_HEIGHT		(12.0f)		// 足の高さ
#define MARGINE			(0.1f)		// 余白
#define SHADOW_POS		(D3DXVECTOR3(m_pos.x, m_pos.y + 1.0f, m_pos.z))	// 影の位置
#define SLOWWALK_FRAME	(40)	// 遅く歩く際のフレーム数
#define FASTWALK_FRAME	(30)	// 早く歩く際のフレーム数
#define SLOWRUN_FRAME	(20)	// 遅く走る際のフレーム数
#define FASTRUN_FRAME	(10)	// 早く走る際のフレーム数
#define FASTEST_RUN		(5)		// 最速で走る際のフレーム数
#define FIELD_POSX		(400.0f)	// 行動ラインを指定
#define KNOCKBACK_Y		(10.0f)		// 跳ね返り高度
#define KNOCKBACK_Z		(-10.0f)	// 跳ね返り速度
#define END_KNOCKBACK	(-0.1f)		// 跳ね返り終了
#define ENABLE_CHANGEFRAME	// フレーム切り替え
//#undef	ENABLE_CHANGEFRAME	// ENABLE_CHANGEFRAMEの無効化
#define ENABLE_KNOCKBACK	// 跳ね返り
//#undef	ENABLE_KNOCKBACK	// ENABLE_KNOCKBACKの無効化

// ファイルパス
#define SETTING_PATH		("data\\SCRIPTS\\pendulum_setting.txt")	// プレイヤー設定情報
#define UPPERMOTION_PATH	("data\\SCRIPTS\\pendulum_uppermotion.txt")	// 上半身モーション
#define UNDERMOTION_PATH	("data\\SCRIPTS\\pendulum_undermotion.txt")	// 下半身モーション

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
	m_pShadowST = NULL;		// 影情報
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
	m_fSpeed = SPEED;
	m_move = D3DXVECTOR3(0.0f, 0.0f, m_fSpeed);
	m_rot = INIT_D3DVEC3;
	
	// モデル読み込み

	// ステンシルシャドウの生成
	if (m_pShadowST != NULL) return E_FAIL;
	m_pShadowST = CShadowST::Create(SHADOW_POS, SHADOW_RADIUS);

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

	// 影の破棄
	m_pShadowST = NULL;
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
		 // 使用されていた場合、モデルを描画
		m_apModel[nCntModel]->Draw();
		
	}

#ifdef ENABLE_MULTITARGETRENDERING
	CCamera* pCamera = CManager::GetCamera();
	LPDIRECT3DSURFACE9 pRenderDef, pZBuffDef;
	D3DVIEWPORT9 viewportDef;
	D3DXMATRIX mtxView, mtxProjectionDef;

	// 現在の状態を保存
	pDevice->GetRenderTarget(0, &pRenderDef);	// レンダリングターゲット
	pDevice->GetDepthStencilSurface(&pZBuffDef);	// Zバッファ
	pDevice->GetViewport(&viewportDef);				// ビューポート
	pDevice->GetTransform(D3DTS_VIEW, &mtxView);	// ビューマトリックス
	pDevice->GetTransform(D3DTS_PROJECTION, &mtxProjectionDef);	// プロジェクションマトリックス

	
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
		if (m_apModel[nCntModel] != NULL)
		{ // 使用されていた場合
			// モデルの描画
			m_apModel[nCntModel]->Draw();
		}
	}

	// レンダリング状態を元に戻す
	pDevice->SetRenderTarget(0, pRenderDef);	// レンダリングターゲット
	pDevice->SetDepthStencilSurface(pZBuffDef);	// Zバッファ
	pDevice->SetViewport(&viewportDef);				// ビューポート
	pDevice->SetTransform(D3DTS_VIEW, &mtxView);	// ビューマトリックス
	pDevice->SetTransform(D3DTS_PROJECTION, &mtxProjectionDef);	// プロジェクションマトリックス

#endif
}