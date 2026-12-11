//==========================================
// 
// デッドゾーン処理[deadzone.h]
// Author : Kajino Hiyori
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "deadzone.h"
#include "input.h"
#include "manager.h"
#include "renderer.h"
#include "texture.h"
#include "scene.h"
#include "game.h"
#include "field.h"

//=============================
// マクロ定義
//=============================
#define DEADZONE_WIDTH	(1000.0f)		// デッドゾーンのサイズ
#define DEADZONE_DEPTH	(10000.0f)		// デッドゾーンのサイズ
#define SCROLL(x)	(0.0005f * x + -0.0001f)	// スクロール速度
#define SCROLL	(-0.01f)	// スクロール速度

//=============================
// 静的メンバ変数宣言
//=============================
const char* CDeadZone::m_apFilenameType[CDeadZone::TYPE_MAX] =
{
	"data\\TEXTURE\\field\\field_10.jpg",	// テクスチャ000
	"data\\TEXTURE\\field\\field_11.jpg",	// テクスチャ001
};
int CDeadZone::m_nNumAll = 0;

//=============================
// コンストラクタ
//=============================
CDeadZone::CDeadZone(CObject::PRIORITY priority): CObjectField(priority)
{
	// メンバ変数の値をクリア
	m_nNumAll++;			// デッドゾーンの総数を加算
}

//=============================
// デストラクタ
//=============================
CDeadZone::~CDeadZone()
{

}

//=============================
// デッドゾーン生成処理
//=============================
CDeadZone* CDeadZone::Create(D3DXVECTOR3 pos)
{
	CDeadZone* pDeadZone = NULL;

	if (pDeadZone == NULL)
	{
		pDeadZone = new CDeadZone;	// インスタンス生成
		
		if (pDeadZone != NULL)
		{ // インスタンス生成に成功
			// デッドゾーンの初期化処理
			pDeadZone->Init(pos);

			return pDeadZone;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CDeadZone::Init(D3DXVECTOR3 pos)
{
	// テクスチャの取得
	CTexture* pTexture = CManager::GetTexture();

	CObjectField::Init(pos, INIT_D3DVEC3, COLOR_WHITE, DEADZONE_WIDTH, DEADZONE_DEPTH);
	for (int nCnt = 0; nCnt < TYPE_MAX; nCnt++)
	{
		CObjectField::SetTextureIdx(pTexture->Register(m_apFilenameType[nCnt]));
	}
	CObjectField::SetScroll(TYPE_001, SCROLL);

	// オブジェクトにタイプを指定
	CObjectField::SetType(TYPE_DEADZONE);
	
	return S_OK;
}

//=============================
// 終了処理
//=============================
void CDeadZone::Uninit(void)
{
	// 総数の減算
	m_nNumAll--;

	// 終了処理
	CObjectField::Uninit();
}

//=============================
// 更新処理
//=============================
void CDeadZone::Update(void)
{
	// フィールドの更新処理
	CObjectField::Update();
}

//=============================
// 描画処理
//=============================
void CDeadZone::Draw(void)
{
	// 描画処理
	CObjectField::Draw();
}