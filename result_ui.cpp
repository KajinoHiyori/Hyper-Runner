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
#include "result.h"
#include "player.h"
#include "result_ui.h"
#include "objectWall.h"
#include "texture.h"
#include "manager.h"
#include "objectX.h"
#include "objectBillboard.h"

//=============================
// マクロ定義
//=============================
#define NUM_BUGDIGIT		(10)	// 正十角形を元に算出
#define BGGWALL_RATE		(1.0f / (float)NUM_BUGDIGIT)	// 割合
#define BUG_LAYER			(2)	// 空のレイヤー数
#define NUM_BUG				(NUM_BUGDIGIT)	// 設定する空の数
#define BUG_SPEED			(0.0002f)	// 空の流れる速度
#define BUG_SPEED_MIN		(0.0001f)	// 最低速度
#define BUG_WIDTH			(50.0f)	// 空の幅
#define BUG_HEIGHT			(150.0f)	// 空の高さ
#define BUG_POSY			(-500.0f)	// 空設置高度
#define BUG_POSZ			(100.0f)	// 空を道より奥に設置
#define GAMEOVER_POS		(D3DXVECTOR3(0.0f, 150.0f, 0.0f))	// リザルトUI生成位置
#define GAMECLEAR_POS		(D3DXVECTOR3(0.0f, 100.0f, 0.0f))	// リザルトUI生成位置
#define RESULTTEXT_RATE		(0.15f)	// 拡大率
#define RESULTTEXT_WIDTH	(484.0f * RESULTTEXT_RATE)	// テクスチャ幅
#define RESULTTEXT_HEIGHT	(154.0f * RESULTTEXT_RATE)	// テクスチャ高度
#define CLEAR_PLAYERPOS		(D3DXVECTOR3(0.0f, 45.0f, 0.0f))	// 位置更新
#define SKY_POS				(D3DXVECTOR3(0.0f, 0.0f, 500.0f))	// 空生成位置
#define SKY_WIDTH			(1280.0f)	// 幅
#define SKY_HEIGHT			(720.0f)	// 高さ
#define SKYWALL_RATE		(1.0f)		// 空のテクスチャサイズ
#define TREE_RADIUS			(40.0f)	// 半径
#define TREE_POS			(D3DXVECTOR3(100.0f, 0.0f, 0.0f))	// 木の配置中心位置
#define TREE_ANGLE			(D3DX_PI * 2.0f / TREE_DIGIT)
#define TREE_SCALE_DEF1		(0.2f)	// 木の拡大率変更基準値
#define TREE_SCAL1E			(D3DXVECTOR3(TREE_SCALE_DEF1, TREE_SCALE_DEF1,TREE_SCALE_DEF1))	// 木の拡大率
#define TREE_ROTSPEED		(0.016f)	// 回転速度
#define GAMEOVER_PATH		("data\\TEXTURE\\result\\gameover.png")	// ゲームオーバー時のテキスト
#define GAMECLEAR_PATH		("data\\TEXTURE\\result\\gameclear.png")	// ゲームクリア時のテキスト
#define ROAD_MODEL			("data\\MODEL\\tree\\road.x")	// 道モデル

//=============================
// 静的メンバ変数
//=============================
const char* CResultUI::m_apGameOverPath[NUM_RESULTUITEXTURE] =
{
	"data\\TEXTURE\\result\\result000.jpg",
	"data\\TEXTURE\\result\\result001.jpg",
};
const char* CResultUI::m_apGameClearPath[NUM_RESULTUITEXTURE] =
{
	"data\\TEXTURE\\multiTexture\\bg000.jpg",
	"data\\TEXTURE\\multiTexture\\bg001.jpg",
};
const char* CResultUI::m_apTreePath[TREE_TYPE] =
{
	"data\\MODEL\\tree\\tree000.x",
	"data\\MODEL\\tree\\tree001.x",
};


//=============================
// コンストラクタ
//=============================
CResultUI::CResultUI(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	m_pText = NULL;	// テキスト表示
	for (int nCntTree = 0; nCntTree < NUM_TREE; nCntTree++)
	{
		m_apTree[nCntTree] = NULL;
	}
	m_fRotTree = 0.0f;	// 木の角度
	m_pRoad = NULL;				// 道モデル
	m_posTree = INIT_D3DVEC3;
	m_bClear = false;	// クリアフラグ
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
CResultUI* CResultUI::Create(bool bClear)
{
	CResultUI* pResult = NULL;	// オブジェクトへのポインタを用意
	if (pResult == NULL)
	{ // NULLが設定できている場合
		pResult = new CResultUI;
		if (pResult != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pResult->Init(bClear);

			// 種類設定
			pResult->SetType(TYPE_RESULTUI);

			return pResult;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CResultUI::Init(bool bClear)
{
	m_bClear = bClear;
	if (m_bClear == true)
	{ // クリア時の初期化処理
		InitClear();
	}
	else
	{ // 失敗時の初期化処理
		InitOver();
	}

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CResultUI::Uninit(void)
{
	// 値のクリア
	m_pText = NULL;	// テキスト表示
	for (int nCntTree = 0; nCntTree < NUM_TREE; nCntTree++)
	{
		m_apTree[nCntTree] = NULL;
	}
	m_pRoad = NULL;				// 道モデル
}

//=============================
// 更新処理
//=============================
void CResultUI::Update(void)
{
	if (m_bClear == false) return;
	// クリア時の更新処理
	UpdateClear();
}

//=============================
// 描画処理
//=============================
void CResultUI::Draw(void)
{
}

//=============================
// ゲームクリア時の初期化処理
//=============================
void CResultUI::InitClear(void)
{
	CTexture* pTexture = CManager::GetTexture();

	// テキスト表示
	m_pText = CBillboard::Create(GAMECLEAR_POS, RESULTTEXT_WIDTH, RESULTTEXT_HEIGHT);
	m_pText->SetTextureIdx(pTexture->Register(GAMECLEAR_PATH));

	// 空を生成
	int aTexture[NUM_RESULTUITEXTURE];
	for (int nCnt = 0; nCnt < BUG_LAYER; nCnt++)
	{
		aTexture[nCnt] = pTexture->Register(m_apGameClearPath[nCnt]);
	}
	CObjectWall* pSky = CObjectWall::Create(SKY_POS, D3DXVECTOR3(0.0f, D3DX_PI, 0.0f), COLOR_WHITE, SKY_WIDTH, SKY_HEIGHT);
	for (int nCnt = 0; nCnt < BUG_LAYER; nCnt++)
	{
		pSky->SetTextureIdx(aTexture[nCnt]);
		pSky->SetScroll(nCnt, BUG_SPEED * (float)nCnt + BUG_SPEED_MIN);
		pSky->SetTexSize(SKYWALL_RATE + SKYWALL_RATE, SKYWALL_RATE, 1.0f, 0.0f);
	}

	// プレイヤー情報更新
	CPlayer* pPlayer = static_cast<CResult*>(CManager::GetScene())->GetPlayer();
	pPlayer->SetRotation(INIT_D3DVEC3);
	pPlayer->SetPosition(CLEAR_PLAYERPOS);

	// 木の生成
	m_posTree = TREE_POS;
	for (int nCnt = 0; nCnt < NUM_TREE; nCnt+= TREE_LINE)
	{
		float fAngle = TREE_ANGLE * (float)nCnt/2.0f;
		fAngle = CMath::AngleNormalize(fAngle);
		D3DXVECTOR3 pos = INIT_D3DVEC3;
		D3DXVECTOR3 rot = INIT_D3DVEC3;
		pos.y = m_posTree.y + sinf(fAngle) * TREE_RADIUS;
		pos.z = m_posTree.z + cosf(fAngle) * TREE_RADIUS;
		rot.x = D3DX_PI * 0.5f - fAngle;
		m_apTree[nCnt] = CObjectX::Create(D3DXVECTOR3(-TREE_POS.x, pos.y, pos.z), rot, m_apTreePath[rand() % TREE_TYPE], true, TREE_SCAL1E);
		m_apTree[nCnt + 1] = CObjectX::Create(D3DXVECTOR3(TREE_POS.x, pos.y, pos.z), rot, m_apTreePath[rand() % TREE_TYPE], true, TREE_SCAL1E);
	}

	// 道の生成
	m_pRoad = CObjectX::Create(D3DXVECTOR3(0.0f, TREE_POS.y, TREE_POS.z), INIT_D3DVEC3, ROAD_MODEL);
}

//=============================
// ゲームオーバー時の初期化処理
//=============================
void CResultUI::InitOver(void)
{
	CTexture* pTexture = CManager::GetTexture();

	int aTexture[NUM_RESULTUITEXTURE];
	for (int nCnt = 0; nCnt < BUG_LAYER; nCnt++)
	{
		aTexture[nCnt] = pTexture->Register(m_apGameOverPath[nCnt]);
	}

	// 各ポリゴンからの距離を算出[AI使用]
	float fRadius = (BUG_WIDTH)*cosf(D3DX_PI / NUM_BUGDIGIT) / sinf(D3DX_PI / NUM_BUGDIGIT);
	for (int nCntSky = 0; nCntSky < NUM_BUG; nCntSky++)
	{ // 空の生成
		float fAngle = (float)nCntSky * (D3DX_PI / (float)NUM_BUGDIGIT) * 2.0f - HALF_D3DXPI;
		fAngle = CMath::AngleNormalize(fAngle);

		D3DXVECTOR3 pos = INIT_D3DVEC3;
		pos.x = sinf(fAngle) * fRadius;
		pos.y = 100.0f;
		pos.z = cosf(fAngle) * fRadius;

		float fAngleSet = CMath::AngleNormalize(fAngle - D3DX_PI);
		CObjectWall* pCode = CObjectWall::Create(pos, D3DXVECTOR3(0.0f, fAngleSet, 0.0f), COLOR_WHITE, BUG_WIDTH, BUG_HEIGHT);
		for (int nCnt = 0; nCnt < BUG_LAYER; nCnt++)
		{
			pCode->SetTextureIdx(aTexture[nCnt]);
			pCode->SetScroll(nCnt, BUG_SPEED * (float)nCnt + BUG_SPEED_MIN);
			pCode->SetTexSize((float)nCntSky* BGGWALL_RATE + BGGWALL_RATE, (float)nCntSky * BGGWALL_RATE, 1.0f, 0.0f);
		}
	}

	// テキスト表示
	m_pText = CBillboard::Create(GAMEOVER_POS, RESULTTEXT_WIDTH, RESULTTEXT_HEIGHT);
	m_pText->SetTextureIdx(pTexture->Register(GAMEOVER_PATH));
}

//=============================
// ゲームクリア時の更新処理
//=============================
void CResultUI::UpdateClear(void)
{
	m_fRotTree -= TREE_ROTSPEED;
	// 木の位置/角度更新処理
	for (int nCnt = 0; nCnt < NUM_TREE; nCnt += TREE_LINE)
	{
		float fAngle = TREE_ANGLE * (float)nCnt / 2.0f + m_fRotTree;
		fAngle = CMath::AngleNormalize(fAngle);
		D3DXVECTOR3 pos = INIT_D3DVEC3;
		D3DXVECTOR3 rot = INIT_D3DVEC3;
		pos.y = m_posTree.y + sinf(fAngle) * TREE_RADIUS;
		pos.z = m_posTree.z + cosf(fAngle) * TREE_RADIUS;
		rot.x = D3DX_PI * 0.5f - fAngle;
		m_apTree[nCnt]->SetPosition(D3DXVECTOR3(-TREE_POS.x, pos.y, pos.z));
		m_apTree[nCnt]->SetRotation(rot);
		m_apTree[nCnt + 1]->SetPosition(D3DXVECTOR3(TREE_POS.x, pos.y, pos.z));
		m_apTree[nCnt + 1]->SetRotation(rot);
	}
	D3DXVECTOR3 rot =  m_pRoad->GetRotation();
	rot.x = -m_fRotTree;
	m_pRoad->SetRotation(rot);
}