//==========================================
// 
// シャッター処理[conveyor.h]
// Author : Kajino Hiyori
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "renderer.h"
#include "conveyor.h"
#include "texture.h"
#include "effect.h"
#include "manager.h"
#include "camera.h"
#include "polygon3D.h"
#include "input.h"
#include "debugproc.h"
#include "player.h"
#include "scene.h"
#include "game.h"
#include "stagemanager.h"
#include "field.h"

//=============================
// マクロ定義
//=============================
#define ROLLER_SPEED	(0.05f)		// ローラーの回転速度
#define RADIUS_ROLLER	(10.0f)		// 半径
#define LENGTH_ROLLER	(100.0f)	// 長さ
#define VTX_MAX			(D3DXVECTOR3(LENGTH_ROLLER, RADIUS_ROLLER, LENGTH_ROLLER))	// 最大サイズ
#define VTX_MIN			(D3DXVECTOR3(-LENGTH_ROLLER, -RADIUS_ROLLER, -LENGTH_ROLLER))	// 最小サイズ
#define ROLLER_SPACE	(20.0f)	// ローラー配置間隔
#define ROLLER_POS(nCnt)	(D3DXVECTOR3(m_pos.x, m_pos.y, (nCnt - 5) * ROLLER_SPACE + ROLLER_SPACE * 0.5f + m_pos.z))	// モデル配置情報
#define CONVEYORSET		("CONVEYORSET")		// CONVEYORSET
#define END_CONVEYORSET	("END_CONVEYORSET")	// END_CONVEYORSET
#define DIR				("DIR")				// DIR

//=============================
// 静的メンバ変数宣言
//=============================
int CConveyor::m_nNumAll = 0;
const char* CConveyor::m_apFilePath[TYPE_MAX] =
{
	"data\\MODEL\\conveyor\\conveyor.x",	// 通常
	"data\\MODEL\\conveyor\\conveyor_fast.x",	// 加速
	"data\\MODEL\\conveyor\\conveyor_slow.x",	// 減速
};

//=============================
// コンストラクタ
//=============================
CConveyor::CConveyor()
{
	m_pShadow = NULL;		// 影情報
	m_pos = INIT_D3DVEC3;	// 位置
	m_rot = INIT_D3DVEC3;	// 角度
	m_nDispIdx = -1;
	m_bDisp = false;		// 表示管理
	m_bDir = true;		// 回転方向[true : 加速 / false : 減速]
	m_fWidth = 0.0f;		// 横幅
	m_fDepth = 0.0f;		// 奥行き
	m_fHeight = 0.0f;		// 高さ
	for (int nCnt = 0; nCnt < NUM_ROLLER; nCnt++)
	{
		m_apRoller[nCnt] = NULL;
	}
	m_nNumAll++;
}

//=============================
// デストラクタ
//=============================
CConveyor::~CConveyor()
{

}

//=============================
// シャッター生成処理
//=============================
CConveyor* CConveyor::Create(D3DXVECTOR3 pos, bool bDir)
{
	CConveyor* pConveyor = NULL;

	if (pConveyor == NULL)
	{
		pConveyor = new CConveyor;	// インスタンス生成
		
		if (pConveyor != NULL)
		{ // インスタンス生成に成功
			// シャッターの初期化処理
			pConveyor->Init(pos, bDir);

			return pConveyor;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CConveyor::Init(D3DXVECTOR3 pos, bool bDir)
{
	m_pos = pos;
	m_bDir = bDir;
	m_fWidth = VTX_MAX.x - VTX_MIN.x;	// 横幅
	m_fHeight = VTX_MAX.y;	// 高さ
	m_fDepth = VTX_MAX.z - VTX_MIN.z;	// 奥行き
	int nIdx = 0;
	if (m_bDir == true)
	{ // 加速用モデルの用意
		nIdx = TYPE_FAST;
	}
	else if (m_bDir == false)
	{
		nIdx = TYPE_SLOW;;
	}

	// モデルの用意
	for (int nCntRoller = 0; nCntRoller < NUM_ROLLER; nCntRoller++)
	{
		m_apRoller[nCntRoller] = CModelX::Create(ROLLER_POS(nCntRoller), INIT_D3DVEC3, m_apFilePath[nIdx]);
	}

	// オブジェクトにタイプを指定
	CObject::SetType(CObject::TYPE_CONVEYOR);

	// 影生成
	m_pShadow = CShadow::Create(CShadow::TYPE_SQUARE, m_pos, INIT_D3DVEC3, FIELD_WIDTH, m_fDepth*0.5f);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CConveyor::Uninit(void)
{
	// 総数の減算
	m_nNumAll--;

	// モデルの終了処理
	for (int nCnt = 0; nCnt < NUM_ROLLER; nCnt++)
	{
		SAFE_UNINIT(m_apRoller[nCnt]);
	}
	m_pShadow = NULL;
}

//=============================
// 更新処理
//=============================
void CConveyor::Update(void)
{
	if (m_bDisp == false) return;

	// ローラーを回転
	RollerRotation();

	if (CManager::GetCamera()->GetPosV().z >= m_pos.z + m_fDepth && CManager::GetCamera()->GetEnebleOperate() == true)
	{ // カメラより奥に行ったら非表示
		Release();
	}

	if (m_pShadow == NULL) return;
	m_pShadow->SetPosition(m_pos);
}

//=============================
// 描画処理
//=============================
void CConveyor::Draw(void)
{
	if (m_bDisp == false) return;	// 非表示中は処理を無視

	// モデルの描画処理
	for (int nCnt = 0; nCnt < NUM_ROLLER; nCnt++)
	{
		if (m_apRoller[nCnt] == NULL) continue;
		m_apRoller[nCnt]->Draw();
	}
}

//=============================
// 行動範囲処理
//=============================
bool CConveyor::OnCollision(D3DXVECTOR3 pos, float fRadius)
{
	if (m_bDisp == false) return false;
	D3DXVECTOR3 posLocal = pos;
	// オブジェクト情報の獲得
	float fWidth = m_fWidth * 0.5f;
	float fDepth = m_fDepth * 0.5f;
	float fAngle = atan2f(fWidth, fDepth);
	float fLength = sqrtf(fWidth * fWidth + fDepth * fDepth);

	// 各頂点の座標計算
	D3DXVECTOR3 posLeftBack = INIT_D3DVEC3;		// モデル左奥の座標
	posLeftBack.x = m_pos.x - sinf(-m_rot.y + fAngle) * (fLength + fRadius);
	posLeftBack.y = 0.0f;
	posLeftBack.z = m_pos.z + cosf(-m_rot.y + fAngle) * (fLength + fRadius);
	D3DXVECTOR3 posRightBack = INIT_D3DVEC3;	// モデル右奥の座標
	posRightBack.x = m_pos.x + sinf(m_rot.y + fAngle) * (fLength + fRadius);
	posRightBack.y = 0.0f;
	posRightBack.z = m_pos.z + cosf(m_rot.y + fAngle) * (fLength + fRadius);
	D3DXVECTOR3 posLeftFront = INIT_D3DVEC3;	// モデル左手前の座標
	posLeftFront.x = m_pos.x - sinf(m_rot.y + fAngle) * (fLength + fRadius);
	posLeftFront.y = 0.0f;
	posLeftFront.z = m_pos.z - cosf(m_rot.y + fAngle) * (fLength + fRadius);
	D3DXVECTOR3 posRightFront = INIT_D3DVEC3;	// モデル右手前の座標
	posRightFront.x = m_pos.x + sinf(-m_rot.y + fAngle) * (fLength + fRadius);
	posRightFront.y = 0.0f;
	posRightFront.z = m_pos.z - cosf(-m_rot.y + fAngle) * (fLength + fRadius);

	D3DXVECTOR3 vecLineLBRB = posRightBack - posLeftBack;	// 左奥→右奥
	D3DXVec3Normalize(&vecLineLBRB, &vecLineLBRB);
	D3DXVECTOR3 vecLineRBRF = posRightFront - posRightBack;	// 右奥→右手前
	D3DXVec3Normalize(&vecLineRBRF, &vecLineRBRF);
	D3DXVECTOR3 vecLineRFLF = posLeftFront - posRightFront;	// 右手前→左手前
	D3DXVec3Normalize(&vecLineRFLF, &vecLineRFLF);
	D3DXVECTOR3 vecLineLFLB = posLeftBack - posLeftFront;	// 左手前→左奥
	D3DXVec3Normalize(&vecLineLFLB, &vecLineLFLB);

	// オブジェクトとの当たり判定[XZ]
	if ((CrossCollisionLeft(posLocal, posLeftBack, vecLineLBRB) == true)		// 左奥基準
		&& (CrossCollisionLeft(posLocal, posRightFront, vecLineRFLF) == true)	// 右手前基準
		&& (CrossCollisionLeft(posLocal, posLeftFront, vecLineLFLB) == true)	// 左手前基準
		&& (CrossCollisionLeft(posLocal, posRightBack, vecLineRBRF) == true))	// 右奥基準
	{ // オブジェクトにめり込んでいる
		return true;
	}
	return false;
}

//=============================
// 最大値取得
//=============================
D3DXVECTOR3 CConveyor::GetVtxMax(void)
{
	return VTX_MAX;
}

//=============================
// 最小値取得
//=============================
D3DXVECTOR3 CConveyor::GetVtxMin(void)
{
	return VTX_MIN;
}

//=============================
// 高度取得
//=============================
float CConveyor::GetHeight(D3DXVECTOR3 pos)
{
	CEffect::Create(D3DXVECTOR3(m_pos.x, m_fHeight + m_pos.y, m_pos.z), INIT_D3DVEC3, COLOR_CYAN, CEffect::TYPE_002, 2);
	return m_fHeight + m_pos.y;
}

//=============================
// 高度取得
//=============================
void CConveyor::RollerRotation(void)
{
	float fRotAdd = ROLLER_SPEED;
	if (m_bDir == false)
	{
		fRotAdd *= -1.0f;	// 回転方向を反転
	}

	for (int nCnt = 0; nCnt < NUM_ROLLER; nCnt++)
	{
		if (m_apRoller[nCnt] == NULL) continue;
		D3DXVECTOR3 rot = m_apRoller[nCnt]->GetRotation();
		rot.x += fRotAdd;
		rot.x = AngleNormalize(rot.x);
		m_apRoller[nCnt]->SetRotation(rot);
	}
}

//=============================
// ステージ配置
//=============================
bool CConveyor::SetStage(const char* pFilePath)
{
	FILE* pFile = fopen(pFilePath, "r");

	if (pFile == NULL)
	{ // 読み込みに失敗
		return false;
	}

	// 外部ファイル読み取り処理を生成
	CLoadScripts* pLoadScripts = new CLoadScripts();

	bool bLoadEnd = false;		// 読み込み終了フラグ
	char aString[MAX_STRING];		// ローカルで文字列を格納
	char aStringCopy[MAX_STRING];	// ローカルで文字列を格納[コピー]
	D3DXVECTOR3 pos = INIT_D3DVEC3;	// 位置
	bool bDir = false;				// コンベア方向

	do
	{ // 文字列のクリア
		memset(&aString[0], 0, sizeof aString);
		memset(&aStringCopy[0], 0, sizeof aStringCopy);

		// 読み込んだ行の文字列判定
		fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
		pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

		if (strstr(&aStringCopy[0], CONVEYORSET) != NULL)
		{ // CONVEYORSETを読み込んだ
			while (1)
			{
				// 文字列のクリア
				memset(&aString[0], 0, sizeof aString);
				memset(&aStringCopy[0], 0, sizeof aStringCopy);

				// 読み込んだ行の文字列判定
				fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
				pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

				if (strstr(&aStringCopy[0], POS) != NULL)
				{ // POSを読み込んだ
					pos = pLoadScripts->LoadVector3(&aStringCopy[0]);
				}
				if (strstr(&aStringCopy[0], DIR) != NULL)
				{ // DIRを読み込んだ
					int nLine = pLoadScripts->LoadInt(&aStringCopy[0]);
					switch (nLine)
					{
					case 0:	// 減速
						bDir = false;
						break;

					case 1:	// 加速
						bDir = true;
						break;

					default:	// 例外は中央に集約
						bDir = true;
						break;
					}

					// コンベア生成
					CConveyor::Create(pos, bDir);
				}
				if (strstr(&aStringCopy[0], END_CONVEYORSET) != NULL)
				{ // END_CONVEYORSETを読み込んだ
					bLoadEnd = true;
					break;
				}
			}
		}
	} while (bLoadEnd == false);

	// ファイルを閉じる
	fclose(pFile);

	// 外部ファイル読み取り処理を破棄
	SAFE_DELETE_SINGULAR(pLoadScripts);

	return true;
}