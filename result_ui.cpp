//========================================================
// 
// Result処理[result_ui.cpp]
// Author : Kajino Hiyori
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "result_ui.h"
#include "objectWall.h"
#include "texture.h"
#include "manager.h"

//=============================
// マクロ定義
//=============================


//=============================
// 静的メンバ変数
//=============================

//=============================
// コンストラクタ
//=============================
CResultUI::CResultUI(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア

}

//=============================
// デストラクタ
//=============================
CResultUI::~CResultUI()
{

}

//=============================
// Result生成処理
//=============================
CResultUI* CResultUI::Create(void)
{
	CResultUI* pResult = NULL;	// オブジェクトへのポインタを用意
	if (pResult == NULL)
	{ // NULLが設定できている場合
		pResult = new CResultUI;
		if (pResult != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pResult->Init();

			// 種類設定
			pResult->SetType(TYPE_RESULTUI);

			return pResult;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}
#define NUM_SKYDIGIT	(10)	// 正十角形を元に算出
#define SKY_LAYER		(2)	// 空のレイヤー数
#define NUM_SKY			(NUM_SKYDIGIT)	// 設定する空の数
#define SKY_SPEED		(0.002f)	// 空の流れる速度
#define SKY_SPEED_MIN	(0.001f)	// 最低速度
#define SKY_WIDTH		(1000.0f)	// 空の幅
#define SKY_HEIGHT		(3000.0f)	// 空の高さ
#define SKY_POSY		(-500.0f)	// 空設置高度
#define SKY_POSZ		(100.0f)	// 空を道より奥に設置
//=============================
// 初期化処理
//=============================
HRESULT CResultUI::Init()
{
	CTexture* pTexture = CManager::GetTexture();

	// 各ポリゴンからの距離を算出[AI使用]
	float fRadius = (SKY_WIDTH)*cosf(D3DX_PI / NUM_SKYDIGIT) / sinf(D3DX_PI / NUM_SKYDIGIT);
	for (int nCntSky = 0; nCntSky < NUM_SKY; nCntSky++)
	{ // 空の生成
		float fAngle = (float)nCntSky * (D3DX_PI / (float)NUM_SKYDIGIT) * 2.0f - HALF_D3DXPI;
		fAngle = AngleNormalize(fAngle);

		D3DXVECTOR3 pos = INIT_D3DVEC3;
		pos.x = sinf(fAngle) * fRadius;
		pos.y = SKY_POSY;
		pos.z = cosf(fAngle) * fRadius;

		float fAngleSet = AngleNormalize(fAngle - D3DX_PI);
		CObjectWall* pCode = CObjectWall::Create(pos, D3DXVECTOR3(0.0f, fAngleSet, 0.0f), COLOR_BLACK, SKY_WIDTH, SKY_HEIGHT);
		//for (int nCnt = 0; nCnt < SKY_LAYER; nCnt++)
		//{
		//	pCode->SetTextureIdx([nCnt]);
		//	pCode->SetScroll(nCnt, SKY_SPEED * (float)nCnt + SKY_SPEED_MIN);
		//}
	}

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CResultUI::Uninit(void)
{
}

//=============================
// 更新処理
//=============================
void CResultUI::Update(void)
{
}

//=============================
// 描画処理
//=============================
void CResultUI::Draw(void)
{
}