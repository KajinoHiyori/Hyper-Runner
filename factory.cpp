//==========================================
// 
// アイテム処理[factory.h]
// Author : Kajino Hiyori
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "factory.h"
#include "texture.h"
#include "effect.h"
#include "manager.h"
#include "camera.h"

//=============================
// マクロ定義
//=============================
#define NUM_LINE		(NUM_FACTORYTYPE / 2)	// 横幅設置数
#define START_POSX		(900.0f)	// X開始位置
#define START_POSY		(-40.0f)	// Y開始位置

//=============================
// 静的メンバ変数宣言
//=============================
int CFactory::m_nNumAll = 0;
const char* CFactory::m_apFilePath[NUM_FACTORYTYPE] =
{
	"data\\MODEL\\factory\\factory000.x",
	"data\\MODEL\\factory\\factory001.x",
	"data\\MODEL\\factory\\factory002.x",
	"data\\MODEL\\factory\\factory003.x",
	"data\\MODEL\\factory\\factory004.x",
	"data\\MODEL\\factory\\factory005.x",
	"data\\MODEL\\factory\\factory006.x",
	"data\\MODEL\\factory\\factory007.x",
};

//=============================
// コンストラクタ
//=============================
CFactory::CFactory(CObject::PRIORITY priority): CObjectX(priority)
{
	m_nNumAll++;
}

//=============================
// デストラクタ
//=============================
CFactory::~CFactory()
{

}

//=============================
// アイテム生成処理
//=============================
CFactory* CFactory::Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, int Type)
{
	CFactory* pFactory = NULL;

	if (pFactory == NULL)
	{
		pFactory = new CFactory;	// インスタンス生成
		
		if (pFactory != NULL)
		{ // インスタンス生成に成功
			// アイテムの初期化処理
			pFactory->Init(pos,rot, Type);

			return pFactory;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CFactory::Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, int nType)
{
	// オブジェクトにタイプを指定
	CObjectX::Init(pos, rot, m_apFilePath[nType]);
	CObjectX::SetType(CObject::TYPE_FACTORY);
	m_nDispIdx = -1;		// 表示管理
	m_bDisp = false;		// 表示管理
	return S_OK;
}

//=============================
// 終了処理
//=============================
void CFactory::Uninit(void)
{
	// 総数の減算
	m_nNumAll--;

	// Xオブジェクトの終了処理
	CObjectX::Uninit();
}

//=============================
// 更新処理
//=============================
void CFactory::Update(void)
{
	if (CManager::GetCamera()->GetPosV().z >= CObjectX::GetPosition().z)
	{ // カメラより奥に行ったら非表示
		Release();
	}
}

//=============================
// 描画処理
//=============================
void CFactory::Draw(void)
{
	if (m_bDisp == false) return;

	// Xオブジェクトの描画処理
	CObjectX::Draw();
}

#define RAND_FACTORYTYPE	(2)	// ランダム値
//=============================
// アイテム生成処理
//=============================
void CFactory::Setter(float fStart, int nDigit)
{
	for (int nCntFactory = 0; nCntFactory < nDigit; nCntFactory++)
	{
		for (int nCntLine = 0; nCntLine < NUM_LINE; nCntLine++)
		//for (int nCntLine = 0; nCntLine < 2; nCntLine++)
		{
			float fPosX = START_POSX + nCntLine * FACTORY_SIZE;
			float fPosZ = fStart + nCntFactory * FACTORY_SIZE;
			int n = (rand() % RAND_FACTORYTYPE) + nCntLine * RAND_FACTORYTYPE;
			CFactory::Create(D3DXVECTOR3(fPosX, START_POSY, fPosZ), D3DXVECTOR3(0.0f, 0.0f, 0.0f), (rand() % RAND_FACTORYTYPE) + nCntLine * RAND_FACTORYTYPE);
			CFactory::Create(D3DXVECTOR3(-fPosX, START_POSY, fPosZ), D3DXVECTOR3(0.0f, D3DX_PI, 0.0f), (rand() % RAND_FACTORYTYPE) + nCntLine * RAND_FACTORYTYPE);
		}
	}
}