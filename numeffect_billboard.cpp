//==========================================
// 
//  数字エフェクト処理[numeffect_billboard.cpp]
// Author : Kajino Hiyori
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "numeffect_billboard.h"
#include "manager.h"
#include "renderer.h"
#include "texture.h"

//=============================
// マクロ定義
//=============================
#define EFFECT_SIZE		(20.0f)		//  数字エフェクトのサイズ
#define FRAME			(3)			// フレーム
#define MAXANIM			(10)			// アニメーション総数
#define TEX_WIDTH		(1.0f / (float)MAXANIM)	// テクスチャ幅
#define TEX_HEIGHT		(1.0f)		// テクスチャ高さ
#define SIZE_RANDOM		((float)(rand() % 20) + 5.0f)	// サイズのランダム値

//=============================
// 静的メンバ変数宣言
//=============================
const char* CNumEffectBillboard::m_pFilename =
{
	"data\\TEXTURE\\number001.png",	// テクスチャ000
};
int CNumEffectBillboard::m_nNumAll = 0;

//=============================
// コンストラクタ
//=============================
CNumEffectBillboard::CNumEffectBillboard(CObject::PRIORITY priority) : CBillboardAnim(priority)
{
	// メンバ変数の値をクリア
	m_move = INIT_D3DVEC3;	// 移動量
	m_col = COLOR_WHITE;	// 色
	m_nNumAll++;			//  数字エフェクトの総数を加算
}

//=============================
// デストラクタ
//=============================
CNumEffectBillboard::~CNumEffectBillboard()
{

}

//=============================
//  数字エフェクト生成処理
//=============================
CNumEffectBillboard* CNumEffectBillboard::Create(D3DXVECTOR3 pos, D3DXVECTOR3 move, D3DXCOLOR col, float fSize)
{
	CNumEffectBillboard* pNumEffectBillboard = NULL;

	if (pNumEffectBillboard == NULL)
	{
		pNumEffectBillboard = new CNumEffectBillboard;	// インスタンス生成

		if (pNumEffectBillboard != NULL)
		{ // インスタンス生成に成功
			//  数字エフェクトの初期化処理
			pNumEffectBillboard->Init(pos, move, col, fSize);

			// 移動量設定
			pNumEffectBillboard->m_move = move;

			return pNumEffectBillboard;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CNumEffectBillboard::Init(D3DXVECTOR3 pos, D3DXVECTOR3 move, D3DXCOLOR col, float fSize)
{
	// テクスチャの取得
	CTexture* pTexture = CManager::GetTexture();

	// テクスチャの読み込み
	int nIdx = pTexture->Register(m_pFilename);

	// 2Dオブジェクトの初期化
	CBillboardAnim::Init(pos, fSize, fSize);
	CBillboardAnim::SetTextureIdx(nIdx);	// テクスチャ指定
	CBillboardAnim::SetColor(col);			// 色指定
	CBillboardAnim::SetAnimInfo(fSize, fSize, FRAME, MAXANIM, TEX_WIDTH, TEX_HEIGHT, false);
	// オブジェクトにタイプを指定
	CBillboardAnim::SetType(TYPE_EFFECT);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CNumEffectBillboard::Uninit(void)
{
	// 総数の減算
	m_nNumAll--;

	// billboardの終了処理
	CBillboardAnim::Uninit();
}

//=============================
// 更新処理
//=============================
void CNumEffectBillboard::Update(void)
{
	// 位置更新
	D3DXVECTOR3 pos = CBillboardAnim::GetPosition();
	pos += m_move;
	CBillboardAnim::SetPosition(pos);

	// アニメーション更新
	CBillboardAnim::Update();
}

//=============================
// 描画処理
//=============================
void CNumEffectBillboard::Draw(void)
{
	// billboardの描画処理
	CBillboardAnim::Draw();
}