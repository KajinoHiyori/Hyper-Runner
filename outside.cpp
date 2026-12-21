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
#include "objectWall.h"
#include "modelX.h"
#include "manager.h"
#include "texture.h"

//=============================
// マクロ定義
//=============================
#define ROAD_POSY		(-40.0f)		// 地面の生成位置
#define ROAD_PATH		("data\\SCRIPTS\\meshskin_road.txt")	// 外部ファイル名
#define ROAD_TEXTURE	("data\\TEXTURE\\field\\field_02.jpg")	// テクスチャ名
#define NUM_SKYDIGIT	(10)	// 正十角形を元に算出
#define SKY_SPEED		(0.002f)	// 空の流れる速度
#define SKY_SPEED_MIN	(0.001f)	// 最低速度
#define SKY_WIDTH		(1000.0f)	// 空の幅
#define SKY_HEIGHT		(3000.0f)	// 空の高さ
#define SKY_POSY		(-500.0f)	// 空設置高度
#define SKY_POSZ		(100.0f)	// 空を道より奥に設置
#define TREE_POSX		(800.0f)	// 木の生成幅
#define TREE_POSZ		(800.0f)	// 木の生成幅
#define TREE_SIZE		(100.0f)	// 木のサイズ
#define TREE_POSY(nCnt)	(-40.0f - nCnt * 20.0f)	// 木の高度

//=============================
// 静的メンバ変数
//=============================
const char* COutside::m_apSkyPath[SKY_LAYER] =
{ 
	"data\\TEXTURE\\multiTexture\\bg000.jpg",
	"data\\TEXTURE\\multiTexture\\bg001.jpg",
};
const char* COutside::m_apTreePath[TREE_TYPE] =
{
	"data\\MODEL\\tree\\tree000.x",
	"data\\MODEL\\tree\\tree001.x",
};

//=============================
// コンストラクタ
//=============================
COutside::COutside(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	m_fLine = 0.0f;	// 外景開始位置
	m_pRoad = NULL;
	for (int nCntSky = 0; nCntSky < NUM_SKY; nCntSky++)
	{
		m_apSky[nCntSky] = NULL;
	}
	for (int nCntTree = 0; nCntTree < NUM_TREE; nCntTree++)
	{
		m_apTree[nCntTree] = NULL;
	}
	m_nDispIdx = -1;		// 表示管理
	m_bDisp = false;		// 表示管理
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
	CTexture* pTexture = CManager::GetTexture();
	m_fLine = fLine;
	// 地面の設定
	m_pRoad = CMeshSkinFlat::Create(ROAD_PATH);
	m_pRoad->SetPosition(D3DXVECTOR3(0.0f, ROAD_POSY, fLine - 10.0f));
	m_pRoad->SetTextureIdx(pTexture->Register(ROAD_TEXTURE));

	// 空の設定
	int aSkyIdx[SKY_LAYER];
	for (int nCnt = 0; nCnt < SKY_LAYER; nCnt++)
	{
		aSkyIdx[nCnt] = pTexture->Register(m_apSkyPath[nCnt]);
	}

	// 各ポリゴンからの距離を算出[AI使用]
	float fRadius = (SKY_WIDTH) * cosf(D3DX_PI / NUM_SKYDIGIT) / sinf(D3DX_PI / NUM_SKYDIGIT);
	for (int nCntSky = 0; nCntSky < NUM_SKY; nCntSky++)
	{ // 空の生成
		float fAngle = (float)nCntSky * (D3DX_PI / (float)NUM_SKYDIGIT) * 2.0f - HALF_D3DXPI;
		fAngle = AngleNormalize(fAngle);
		
		D3DXVECTOR3 pos = INIT_D3DVEC3;
		pos.x = sinf(fAngle) * fRadius;
		pos.y = SKY_POSY;
		pos.z = cosf(fAngle) * fRadius + fLine + SKY_POSZ;

		float fAngleSet = AngleNormalize(fAngle - D3DX_PI); 
		m_apSky[nCntSky] = CObjectWall::Create(pos, D3DXVECTOR3(0.0f, fAngleSet, 0.0f), COLOR_WHITE, SKY_WIDTH, SKY_HEIGHT, CObjectWall::CENTER_BUTTON);
		for (int nCnt = 0; nCnt < SKY_LAYER; nCnt++)
		{
			m_apSky[nCntSky]->SetTextureIdx(aSkyIdx[nCnt]);
			m_apSky[nCntSky]->SetScroll(nCnt, SKY_SPEED * (float)nCnt + SKY_SPEED_MIN);
		}
	}

	// 木の生成
	for (int nCntTree = 0; nCntTree < TREE_DEPTH; nCntTree++)
	{
		for (int nCntLine = 0; nCntLine < TREE_LINE; nCntLine +=2)
		{
			float fPosX = TREE_POSX + nCntLine * TREE_SIZE;
			float fPosZ = fLine + nCntTree * TREE_SIZE + TREE_POSZ;
			m_apTree[nCntTree * TREE_LINE + nCntLine] = CModelX::Create(D3DXVECTOR3(fPosX, TREE_POSY(nCntTree), fPosZ), D3DXVECTOR3(0.0f, 0.0f, 0.0f), m_apTreePath[(rand() % TREE_TYPE)]);
			m_apTree[nCntTree * TREE_LINE + nCntLine + 1] = CModelX::Create(D3DXVECTOR3(-fPosX, TREE_POSY(nCntTree), fPosZ), D3DXVECTOR3(0.0f, D3DX_PI, 0.0f), m_apTreePath[(rand() % TREE_TYPE)]);
		}
	}

	return S_OK;
}

//=============================
// 終了処理
//=============================
void COutside::Uninit(void)
{
	m_pRoad = NULL;
	for (int nCntSky = 0; nCntSky < NUM_SKY; nCntSky++)
	{
		m_apSky[nCntSky] = NULL;
	}
	for (int nCntTree = 0; nCntTree < NUM_TREE; nCntTree++)
	{
		SAFE_UNINIT(m_apTree[nCntTree]);
	}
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
	if (m_bDisp == false) return;

	for (int nCntTree = 0; nCntTree < NUM_TREE; nCntTree++)
	{
		if (m_apTree[nCntTree] == NULL) continue;
		m_apTree[nCntTree]->Draw();
	}
}

//=============================
// 描画管理
//=============================
void COutside::SetDisp(bool bDisp)
{
	m_bDisp = bDisp;

	m_pRoad->SetDisp(m_bDisp);

	for (int nCntSky = 0; nCntSky < NUM_SKY; nCntSky++)
	{
		m_apSky[nCntSky]->SetDisp(m_bDisp);
	}
}