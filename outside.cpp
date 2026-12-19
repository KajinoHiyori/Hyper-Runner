//========================================================
// 
// Outside処理[outside.cpp]
// Author : Kajino Hiyori
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "outside.h"
#include "meshskin_flat.h"

//=============================
// マクロ定義
//=============================
#define ROAD_PATH	("data\\SCRIPTS\\meshskin_flat.txt")	// 外部ファイル名
//=============================
// コンストラクタ
//=============================
COutside::COutside(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	m_bDisp = false;
	m_pRoad = NULL;
}

//=============================
// デストラクタ
//=============================
COutside::~COutside()
{

}

//=============================
// Outside生成処理
//=============================
COutside* COutside::Create(float fLine)
{
	COutside* pOutside = NULL;	// オブジェクトへのポインタを用意
	if (pOutside == NULL)
	{ // NULLが設定できている場合
		pOutside = new COutside;
		if (pOutside != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pOutside->Init(fLine);

			// 種類設定
			pOutside->SetType(TYPE_OUTSIDE);

			return pOutside;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT COutside::Init(float fLine)
{
	m_pRoad = CMeshSkinFlat::Create(ROAD_PATH);
	m_pRoad->SetPosition(D3DXVECTOR3(0.0f, -40.0f, fLine));
	return S_OK;
}

//=============================
// 終了処理
//=============================
void COutside::Uninit(void)
{
	m_pRoad = NULL;
}

//=============================
// 更新処理
//=============================
void COutside::Update(void)
{
}

//=============================
// 描画処理
//=============================
void COutside::Draw(void)
{
}