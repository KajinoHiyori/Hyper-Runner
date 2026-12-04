//==========================================
// 
// シャッター処理[shutter.h]
// Author : Kajino Hiyori
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "shutter.h"
#include "texture.h"
#include "effect.h"
#include "manager.h"
#include "camera.h"

//=============================
// マクロ定義
//=============================

//=============================
// 静的メンバ変数宣言
//=============================
int CShutter::m_nNumAll = 0;
const char* CShutter::m_pFilePath = "data\\MODEL\\factory\\shutter.x";

//=============================
// コンストラクタ
//=============================
CShutter::CShutter(CObject::PRIORITY priority): CObjectX(priority)
{
	m_nNumAll++;
}

//=============================
// デストラクタ
//=============================
CShutter::~CShutter()
{

}

//=============================
// シャッター生成処理
//=============================
CShutter* CShutter::Create(D3DXVECTOR3 pos)
{
	CShutter* pShutter = NULL;

	if (pShutter == NULL)
	{
		pShutter = new CShutter;	// インスタンス生成
		
		if (pShutter != NULL)
		{ // インスタンス生成に成功
			// シャッターの初期化処理
			pShutter->Init(pos);

			return pShutter;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CShutter::Init(D3DXVECTOR3 pos)
{
	// オブジェクトにタイプを指定
	CObjectX::Init(pos, INIT_D3DVEC3, m_pFilePath);
	CObjectX::SetType(CObject::TYPE_SHUTTER);
	return S_OK;
}

//=============================
// 終了処理
//=============================
void CShutter::Uninit(void)
{
	// 総数の減算
	m_nNumAll--;

	// Xオブジェクトの終了処理
	CObjectX::Uninit();
}

//=============================
// 更新処理
//=============================
void CShutter::Update(void)
{
	if (CManager::GetCamera()->GetPosV().z >= CObjectX::GetPosition().z)
	{ // カメラより奥に行ったら非表示
		Release();
	}
}

//=============================
// 描画処理
//=============================
void CShutter::Draw(void)
{
	// Xオブジェクトの描画処理
	CObjectX::Draw();
}
