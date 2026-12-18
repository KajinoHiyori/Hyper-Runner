//========================================================
// 
// TitleUI処理[title_ui.cpp]
// Author : Kajino Hiyori
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "title_ui.h"
#include "polygon3D.h"
#include "texture.h"
#include "manager.h"

//=============================
// マクロ定義
//=============================
#define POS_LOGO		(D3DXVECTOR3(-222.0f, 800.0f, -201.0f))	// ロゴ位置
#define RATE_LOGO		(0.45f)		// ロゴ拡大率
#define WIDTH_LOGO		(484.0f * RATE_LOGO)	// ロゴ幅
#define HEIGHT_LOGO		(154.0f * RATE_LOGO)	// ロゴ高度
#define PATH_LOGO		("data\\TEXTURE\\title\\title_logo.png")	// ロゴ情報
#define POS_START		(D3DXVECTOR3(POS_LOGO.x, POS_LOGO.y - HEIGHT_LOGO, POS_LOGO.z))	// スタート位置
#define RATE_START		(RATE_LOGO)		// スタート拡大率
#define WIDTH_START		(1119.0f * RATE_START)	// スタート幅
#define HEIGHT_START	(247.0f * RATE_START)	// スタート高度
#define PATH_START		("data\\TEXTURE\\title\\title_pressstart.png")	// スタート情報

//=============================
// 静的メンバ変数
//=============================
//=============================
// コンストラクタ
//=============================
CTitleUI::CTitleUI(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	m_pLogo = NULL;
	m_pStart = NULL;
}

//=============================
// デストラクタ
//=============================
CTitleUI::~CTitleUI()
{

}

//=============================
// TitleUI生成処理
//=============================
CTitleUI* CTitleUI::Create(void)
{
	CTitleUI* pTitleUI = NULL;	// オブジェクトへのポインタを用意
	if (pTitleUI == NULL)
	{ // NULLが設定できている場合
		pTitleUI = new CTitleUI;
		if (pTitleUI != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pTitleUI->Init();

			// 種類設定
			pTitleUI->SetType(TYPE_TITLEUI);

			return pTitleUI;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CTitleUI::Init()
{
	CTexture* pTexture = CManager::GetTexture();
	
	// ロゴ生成
	if (m_pLogo != NULL) return E_FAIL;
	m_pLogo = CPolygon3D::Create(POS_LOGO, INIT_D3DVEC3, COLOR_WHITE, WIDTH_LOGO, HEIGHT_LOGO, CPolygon3D::LEFT_TOP);
	m_pLogo->SetTextureIdx(pTexture->Register(PATH_LOGO));

	// 開始生成
	if (m_pStart != NULL) return E_FAIL;
	m_pStart = CPolygon3D::Create(POS_START, INIT_D3DVEC3, COLOR_WHITE, WIDTH_START, HEIGHT_START, CPolygon3D::LEFT_TOP);
	m_pStart->SetTextureIdx(pTexture->Register(PATH_START));

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CTitleUI::Uninit(void)
{
	// ポリゴンの破棄
	SAFE_UNINIT(m_pLogo);
	SAFE_UNINIT(m_pStart);
}

//=============================
// 更新処理
//=============================
void CTitleUI::Update(void)
{
}

//=============================
// 描画処理
//=============================
void CTitleUI::Draw(void)
{
	if (m_pLogo == NULL) return;
	m_pLogo->Draw();

	if (m_pStart == NULL) return;
	m_pStart->Draw();
}