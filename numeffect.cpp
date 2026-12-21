//==========================================
// 
//  数字エフェクト処理[numeffect.cpp]
// Author : Kajino Hiyori
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "numeffect.h"
#include "manager.h"
#include "renderer.h"
#include "texture.h"
#include "camera.h"

//=============================
// マクロ定義
//=============================
#define EFFECT_SIZE		(20.0f)		// スモークのサイズ
#define FRAME			(7)			// フレーム
#define MAXANIM			(10)			// アニメーション総数
#define TEX_WIDTH		(1.0f / (float)MAXANIM)	// テクスチャ幅
#define TEX_HEIGHT		(1.0f)		// テクスチャ高さ

//=============================
// 静的メンバ変数宣言
//=============================
const char* CNumberEffect::m_pFilename =
{
	"data\\TEXTURE\\number001.png",	// テクスチャ000
};
int CNumberEffect::m_nNumAll = 0;

//=============================
// コンストラクタ
//=============================
CNumberEffect::CNumberEffect(CObject::PRIORITY priority) : CObject3DAnim(priority)
{
	// メンバ変数の値をクリア
	m_move = INIT_D3DVEC3;	// 移動量
	m_col = COLOR_WHITE;	// 色
	m_nNumAll++;			// スモークの総数を加算
}

//=============================
// デストラクタ
//=============================
CNumberEffect::~CNumberEffect()
{

}

//=============================
// スモーク生成処理
//=============================
CNumberEffect* CNumberEffect::Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, D3DXVECTOR3 move, D3DXCOLOR col, float fSize)
{
	CNumberEffect* pNumberEffect = NULL;

	if (pNumberEffect == NULL)
	{
		pNumberEffect = new CNumberEffect;	// インスタンス生成

		if (pNumberEffect != NULL)
		{ // インスタンス生成に成功
			// スモークの初期化処理
			pNumberEffect->Init(pos, rot, move, col, fSize);

			// 移動量設定
			pNumberEffect->m_move = move;

			return pNumberEffect;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CNumberEffect::Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, D3DXVECTOR3 move, D3DXCOLOR col, float fSize)
{
	// テクスチャの取得
	CTexture* pTexture = CManager::GetTexture();

	// テクスチャの読み込み
	int nIdx = pTexture->Register(m_pFilename);

	// 3Dオブジェクトの初期化
	CObject3DAnim::Init(pos, rot,  fSize, fSize);
	CObject3DAnim::SetTextureIdx(nIdx);	// テクスチャ指定
	CObject3DAnim::SetColor(col);			// 色指定
	CObject3DAnim::SetAnimInfo(fSize, fSize, FRAME, MAXANIM, TEX_WIDTH, TEX_HEIGHT, false);
	// オブジェクトにタイプを指定
	CObject3DAnim::SetType(TYPE_NUMEFFECT);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CNumberEffect::Uninit(void)
{
	// 総数の減算
	m_nNumAll--;

	// billboardの終了処理
	CObject3DAnim::Uninit();
}

#define DEAD_LINE	(9800.0f)	// 破棄ライン
//=============================
// 更新処理
//=============================
void CNumberEffect::Update(void)
{
	// 位置更新
	D3DXVECTOR3 pos = CObject3DAnim::GetPosition();
	pos += m_move;

	if (CManager::GetCamera()->GetPosV().z >= pos.z || pos.z >= DEAD_LINE)
	{ // 自身を破棄
		Release();
		return;
	}

	CObject3DAnim::SetPosition(pos);

	// アニメーション更新
	CObject3DAnim::Update();
}

//=============================
// 描画処理
//=============================
void CNumberEffect::Draw(void)
{
	// billboardの描画処理
	CObject3DAnim::Draw();
}