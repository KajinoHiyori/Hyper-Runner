//==========================================
// 
// パーティクル処理[particle.h]
// Author : Kajino Hiyori
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "particle.h"
#include "input.h"
#include "manager.h"
#include "renderer.h"
#include "effect.h"
#include "smoke.h"
#include "numeffect_billboard.h"
#include "debugproc.h"

//=============================
// マクロ定義
//=============================
#define FIREFLOWER_MAX	(1)		// 1フレーム当たりの最大数[花火型]
#define FIRE_MAX		(10)	// 1フレーム当たりの最大数
#define DIGG_MAX		(3)		// 1フレーム当たりの最大数[掘り返し型]
#define FIREFLOWER_LIFE	(60)	// パーティクルの寿命[花火型]
#define FIREFLOWER_POS	(10.0f)	// 発生位置の設定[花火型]
#define EFFECT_LIFE		(30)	// エフェクトの寿命
#define SPEED_EXPLOSION	(1.5f)	// 爆発速度
#define MOVE_PARTICLE	(10)					// パーティクル移動量のランダム数
#define MOVE_HALF		(MOVE_PARTICLE / 2)		// パーティクル移動量のランダム数
#define MOVE_ADJUST		(1.0f)		// 移動量の値を指定
#define MOVE_MIN		(4.0f)		// 最低限の移動量
#define ANGLE_DOUBLE	(629)		// 角度の最大数(*2)
#define MAX_ANGLE		(314)		// 角度の最大数
#define ANGLE_ADJUST	(100.0f)	// 角度の値を指定
#define CRASH_SIZE		(5.0f)		// 衝突時のエフェクトサイズ
#define RANDOM_ROT		(D3DXVECTOR3(RAND_ROT, RAND_ROT, RAND_ROT))	// ランダムで角度を設定
#define RAND_MODELSCALE	((float)(rand() % 5) * 0.5f)	// 出現サイズのランダム化
#define SOIL_RANDOM		((float)(rand() % 20) + 5.0f)	// 土エフェクトのサイズ
#define DIGG_RANDOM		((float)(rand() % 10) * 0.1f + 0.5f)	// 掘り返しのサイズ
#define FIRE_MOVE		(D3DXVECTOR3((float)(rand() % MOVE_PARTICLE - MOVE_HALF) * 0.5f, (float)(rand() % 15) * 2.0f, (float)(rand() % MOVE_PARTICLE - MOVE_HALF) * 0.5f))	// 火柱の移動量
#define SIZE_NUMEFFECT	((float)(rand() % 10) * 1.5f + 3.0f)	// 数字エフェクトのサイズ
#define NUM_NUMEFFECT	((float)(rand() % 10))	// 数字エフェクトの発生個数

//=============================
// 静的メンバ変数宣言
//=============================
int CParticle::m_nNumAll = 0;	// 総数のクリア

//=============================
// コンストラクタ
//=============================
CParticle::CParticle(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	m_nLife = 0;	// パーティクル管理の値をクリア
	m_nMax = 0;  // 1フレーム当たりの最大数をクリア
	m_col = COLOR_WHITE;	// 色指定
	m_type = TYPE_FIREFLOWER;	// 種類
	m_bGravity = false;	// 重力判定
	m_modelType = CParticleX::TYPE_000;	// モデルの種類
	m_nNumAll++;	// 総数の加算
}

//=============================
// デストラクタ
//=============================
CParticle::~CParticle()
{

}

//=============================
// パーティクル生成処理
//=============================
CParticle* CParticle::Create(D3DXVECTOR3 pos, TYPE type, D3DXCOLOR col, int nLife, bool bGravity)
{
	CParticle* pParticle = NULL;

	if (pParticle == NULL)
	{
		pParticle = new CParticle;
		if (pParticle != NULL)
		{ // インスタンス生成に成功
			// パーティクルの初期化処理
			pParticle->Init(pos, type);
			switch (type)
			{
			case TYPE_FIRE:	// 火柱
				pParticle->m_nMax = FIRE_MAX;
				break;

			case TYPE_NUMEFFECT:	// 数字エフェクト
				pParticle->m_nMax = NUM_NUMEFFECT;
				break;

			default:
				pParticle->m_nMax = FIREFLOWER_MAX;	// 最大数設定
			}
			pParticle->m_nLife = nLife;	// パーティクルの寿命
			pParticle->m_col = col;	// 色指定
			pParticle->m_bGravity = bGravity;

			return pParticle;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}

//=============================
// パーティクル生成処理
//=============================
CParticle* CParticle::Create(D3DXVECTOR3 pos, CParticleX::TYPE modeltype, D3DXCOLOR col, int nLife)
{
	CParticle* pParticle = NULL;

	if (pParticle == NULL)
	{
		pParticle = new CParticle;
		pParticle->m_type = TYPE_MODEL;
		if (pParticle != NULL)
		{ // インスタンス生成に成功
			pParticle->m_nMax = FIREFLOWER_MAX;	// 最大数設定
			// パーティクルの初期化処理
			pParticle->Init(pos, modeltype, col, nLife);

			return pParticle;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}


//=============================
// 初期化処理
//=============================
HRESULT CParticle::Init(D3DXVECTOR3 pos, TYPE type)
{
	// 設定位置の保存
	m_pos = pos;

	D3DXVECTOR3 posLocal = INIT_D3DVEC3;	// ローカルで位置保存
	m_type = type;	// 種類格納

	SetType(TYPE_PARTICLE);

	return S_OK;
}

//=============================
// 初期化処理
//=============================
HRESULT CParticle::Init(D3DXVECTOR3 pos, CParticleX::TYPE modeltype, D3DXCOLOR col, int nLife)
{
	// 設定位置の保存
	m_pos = pos;
	m_modelType = modeltype;
	m_col = col;
	m_nLife = nLife;

	SetType(TYPE_PARTICLE);	

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CParticle::Uninit(void)
{
	m_nNumAll--;	// 総数の減算
}

//=============================
// 更新処理
//=============================
void CParticle::Update(void)
{
	m_nLife--;	// 寿命の減少

	CDebugProc* pDebugProc = CManager::GetDebugProc();

	if (m_nLife <= 0)
	{ // 寿命が尽きた
		// 終了処理
		Release();
		return;	// 早期リターン
	}

	D3DXVECTOR3 pos = INIT_D3DVEC3;	// 発生位置の設定
	// エフェクトの用意
	int nCntEffect = 0;	// エフェクト数の計算

	while (1)
	{
		D3DXCOLOR col = COLOR_WHITE;	// 色指定
		CEffect* pEffect = NULL;		// エフェクト指定
		// 初期化が行われている&&寿命が残っている
		// 位置、移動量設定
		pos = m_pos;
		D3DXVECTOR3 move = INIT_D3DVEC3;	// 移動量の設定
		move.x = (float)(rand() % MOVE_PARTICLE - MOVE_HALF) * SPEED_EXPLOSION;
		move.y = (float)(rand() % MOVE_HALF) * SPEED_EXPLOSION;
		move.z = (float)(rand() % MOVE_PARTICLE - MOVE_HALF) * SPEED_EXPLOSION;
		D3DXVECTOR3 scl = INIT_D3DVEC3;	// 拡大率の変更

		switch (m_type)
		{
		case TYPE_RANDCOL:	// 色ランダム
			col.r = RAND_COLOR;
			col.g = RAND_COLOR;
			col.b = RAND_COLOR;
			col.a = 1.0f;
			CEffect::Create(pos, move, col, CEffect::TYPE_001, EFFECT_LIFE, m_bGravity);
			break;

		case TYPE_EXPLOSION:	// 爆発
			col = m_col;
			CEffect::Create(pos, move, col, CEffect::TYPE_000, EFFECT_LIFE, m_bGravity);
			break;

		case TYPE_FIRE:	// 火柱
			CEffect::Create(pos, FIRE_MOVE, col, CEffect::TYPE_000, EFFECT_LIFE, m_bGravity);
			break;

		case TYPE_MODEL:	// モデル
			scl.x = RAND_MODELSCALE;
			scl.y = scl.x;
			scl.z = scl.x;
			move = INIT_D3DVEC3;	// 移動量の設定
			move.x = sinf((float)((rand() % 628) - 314) / 100.0f) * 10.0f;
			move.y = (rand() % 10 + 0.5f);
			move.z = cosf((rand() % 628 - 314) / 100.0f) * 10.0f;
			CParticleX::Create(pos, RANDOM_ROT, move, scl, m_modelType, m_col);
			break;

		case TYPE_NUMEFFECT:	// 数字エフェクト
			move.x = (float)(rand() % MOVE_PARTICLE - MOVE_HALF) * SPEED_EXPLOSION;
			move.y = (float)(rand() % MOVE_HALF) * SPEED_EXPLOSION * 0.5f;
			move.z = (float)(rand() % MOVE_PARTICLE - MOVE_HALF) * SPEED_EXPLOSION;
			CNumEffectBillboard::Create(pos, move, col, SIZE_NUMEFFECT);
			break;

		default:
			col = m_col;
			CEffect::Create(pos, move, col, CEffect::TYPE_000, EFFECT_LIFE, m_bGravity);
			break;
		}
		
		nCntEffect++;	// 1フレーム当たりの生成数をカウント

		if (nCntEffect > m_nMax)
		{ // 規定値を越えたら処理を抜ける
			break;
		}
	}
}

//=============================
// 描画処理
//=============================
void CParticle::Draw(void)
{

}
