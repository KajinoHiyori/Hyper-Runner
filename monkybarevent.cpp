//==========================================
// 
// 雲梯一括管理処理[monkybarevent.cpp]
// Author : Kajino Hiyori
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "monkybar.h"
#include "monkybarevent.h"
#include "player.h"
#include "manager.h"
#include "debugproc.h"
#include "loadscripts.h"
#include "camera.h"

//=============================
// マクロ定義
//=============================
#define BAR_RADIUS			(50.0f)			// 雲梯の半径
#define BAR_LENGTH			(100.0f)		// 雲梯の幅
#define BAR_DEPTH			(74.18f)	// 雲梯同士の間隔
#define BAR_POS(nCntBar)	(D3DXVECTOR3(m_pos.x, m_pos.y, m_pos.z + nCntBar * BAR_DEPTH))	// 雲梯の生成位置
#define MONKYBARSET		("MONKYBARSET")		// MONKYBARSET
#define END_MONKYBARSET	("END_MONKYBARSET")	// END_MONKYBARSET
#define NUM				("NUM")				// NUM

//=============================
// コンストラクタ
//=============================
CMonkyBarEvent::CMonkyBarEvent(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	m_apBar = NULL;		// 雲梯
	m_pos = INIT_D3DVEC3;	// 基準位置
	m_nNumBar = 0;		// 雲梯の本数
	m_nIdxCollision = -1;	// 現在接地中の雲梯
	m_fLeft = 0.0f;		// 左端
	m_fRight = 0.0f;	// 右端
	m_fDepth = 0.0f;	// 奥
	m_fFront = 0.0f;	// 手前
	m_bCurrent = false;	// 過去にぶら下がっていたか
	m_nDispIdx = -1;		// 表示管理
	m_bDisp = false;		// 表示管理
}

//=============================
// デストラクタ
//=============================
CMonkyBarEvent::~CMonkyBarEvent()
{

}

//=============================
// 生成処理
//=============================
CMonkyBarEvent* CMonkyBarEvent::Create(D3DXVECTOR3 pos, int nNum)
{
	CMonkyBarEvent* pMonkyBarEvent = NULL;

	if (pMonkyBarEvent == NULL)
	{
		pMonkyBarEvent = new CMonkyBarEvent;	// インスタンス生成

		if (pMonkyBarEvent != NULL)
		{ // インスタンス生成に成功
			// 雲梯の初期化処理
			pMonkyBarEvent->Init(pos, nNum);

			return pMonkyBarEvent;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CMonkyBarEvent::Init(D3DXVECTOR3 pos, int nNum)
{
	m_nNumBar = nNum;
	m_pos = pos;
	// バーの用意[手前からインデックスが小さくなる]
	m_apBar = new CMonkyBar*[m_nNumBar];
	for (int nCntBar = 0; nCntBar < m_nNumBar; nCntBar++)
	{
		m_apBar[nCntBar] = CMonkyBar::Create(BAR_POS(nCntBar));
	}

	// 各情報を指定
	m_fFront = m_pos.z - BAR_RADIUS;
	m_fDepth = m_pos.z + m_nNumBar * BAR_DEPTH + BAR_RADIUS;
	m_fLeft = m_pos.x - BAR_LENGTH;
	m_fRight = m_pos.x + BAR_LENGTH;

	SetType(CObject::TYPE_MONKYBAREVENT);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CMonkyBarEvent::Uninit(void)
{
	SAFE_DELETE_PLURAL(m_apBar);
}

//=============================
// 更新処理
//=============================
void CMonkyBarEvent::Update(void)
{
	if (m_bDisp == false) return;

	for (int nCntBar = 0; nCntBar < m_nNumBar; nCntBar++)
	{
		if (m_apBar[nCntBar] == NULL) continue;
		if (nCntBar < m_nIdxCollision - 1)
		{
			m_apBar[nCntBar]->SetDisp(false);
		}
	}

	if (CManager::GetCamera()->GetPosV().z >= m_apBar[m_nNumBar - 1]->GetPosition().z && CManager::GetCamera()->GetEnebleOperate() == true)
	{ // 自身を破棄
		Release();

		for (int nCntBar = 0; nCntBar < m_nNumBar; nCntBar++)
		{ // 雲梯を破棄
			if (m_apBar[nCntBar] == NULL) continue;
			m_apBar[nCntBar]->Release();
		}
	}
}

//=============================
// 描画処理
//=============================
void CMonkyBarEvent::Draw(void)
{

}

//=============================
// 破棄処理
//=============================
void CMonkyBarEvent::Release(void)
{
	for (int nCntBar = 0; nCntBar < m_nNumBar; nCntBar++)
	{ // バーの破棄
		if (m_apBar[nCntBar] == NULL) continue;
		m_apBar[nCntBar]->Release();
		m_apBar[nCntBar] = NULL;
	}

	// 自身の破棄
	CObject::Release();
}

//=============================
// 破棄処理
//=============================
CMonkyBarEvent* CMonkyBarEvent::CollisionArea(D3DXVECTOR3 pos, CPlayer* pPlayer)
{
	if (m_bDisp == false) return NULL;	// 非表示の場合更新なし

	CManager::GetDebugProc()->Print("m_fLeft %f, m_fRight %f, m_fFront %f, m_fDepth %f\n", m_fLeft, m_fRight, m_fFront, m_fDepth);

	if (pos.x <= m_fLeft || pos.x >= m_fRight || pos.z <= m_fFront || pos.z >= m_fDepth)
	{
		return NULL;	// XZ方向で範囲外
	}
	CPlayer::MOVESTATE moveState = pPlayer->GetMoveState();
	if (sqrtf((pos.y - m_pos.y) * (pos.y - m_pos.y)) >= BAR_RADIUS && (moveState == CPlayer::MOVESTATE_NONE || moveState == CPlayer::MOVESTATE_READY))
	{
		return NULL;
	}
	
	if (m_bCurrent == true) return this;

	// 最も近いバーを設定
	float* pLength = new float[m_nNumBar];
	float* pLengthSort = new float[m_nNumBar];
	for (int nCntBar = 0; nCntBar < m_nNumBar; nCntBar++)
	{
		pLength[nCntBar] = sqrtf((m_apBar[nCntBar]->GetPosition().z - pos.z) * (m_apBar[nCntBar]->GetPosition().z - pos.z));
		pLengthSort[nCntBar] = pLength[nCntBar];
	}

	// 近い順に並べ替える
	float fSub = 0.0f; // 判定用仮代入
	for (int nCount = 0; nCount < m_nNumBar; nCount++)
	{
		for (int nCount1 = 0; nCount1 < m_nNumBar; nCount1++)
		{
			if (pLengthSort[nCount] < pLengthSort[nCount1])
			{ // ソート
				fSub = pLengthSort[nCount];				// 仮代入に先頭要素を代入
				pLengthSort[nCount] = pLengthSort[nCount1];	// 判定した数字を先頭要素に代入する
				pLengthSort[nCount1] = fSub;				// 数値を戻す
			}
		}
	}

	// どれが一番近いかを判定
	int nIdx = -1;
	for (int nCount = 0; nCount < m_nNumBar; nCount++)
	{
		if (pLength[nCount] == pLengthSort[0])
		{
			nIdx = nCount;
		}
	}

	if (nIdx == -1)
	{ // ソートエラー
		SAFE_DELETE_PLURAL(pLength);
		SAFE_DELETE_PLURAL(pLengthSort); 
		return NULL;
	}

	m_nIdxCollision = nIdx;
	// 長さを破棄
	SAFE_DELETE_PLURAL(pLength);
	SAFE_DELETE_PLURAL(pLengthSort);
	m_bCurrent = true;

	return this;
}

//=============================
// 破棄処理
//=============================
CMonkyBar* CMonkyBarEvent::CollisionBar(int nKey, int nKeyOld)
{
	if (m_bDisp == false) return NULL;

	if (nKey != nKeyOld)
	{
		m_nIdxCollision++;
	}
	if (m_nIdxCollision >= m_nNumBar)
	{
		return NULL;
	}
	
	CManager::GetDebugProc()->Print("m_nIdxCollision %d\n", m_nIdxCollision);
	return m_apBar[m_nIdxCollision];
}

//=============================
// 描画インデックス指定
//=============================
void CMonkyBarEvent::SetDispIdx(int nIdx)
{
	m_nDispIdx = nIdx;
}

//=============================
// 描画フラグ指定
//=============================
void CMonkyBarEvent::SetDisp(bool bDisp)
{
	m_bDisp = bDisp;
	for (int nCntBar = 0; nCntBar < m_nNumBar; nCntBar++)
	{
		m_apBar[nCntBar]->SetDisp(m_bDisp);
	}
}

//=============================
// 雲梯配置情報読み取り
//=============================
void CMonkyBarEvent::LoadSetting(const char* pFileName)
{
	// スクリプト読み込み処理インスタンス生成
	CLoadScripts* pLoadScripts = NULL;
	pLoadScripts = new CLoadScripts;

	bool bLoadEnd = false;		// 読み込み終了フラグ
	char aString[MAX_STRING];		// ローカルで文字列を格納
	char aStringCopy[MAX_STRING];	// ローカルで文字列を格納[コピー]
	char aFileName[MAX_STRING];	// ローカルで文字列を格納[コピー]
	memset(&aFileName[0], 0, sizeof aFileName);
	D3DXVECTOR3 pos;	// 位置
	int nNum = 0;	// 総数

	// ファイルを開く
	FILE* pFile = fopen(pFileName, "r");

	if (pFile == NULL)
	{ // 読み込みに失敗
		return;
	}

	do
	{ // 文字列のクリア
		memset(&aString[0], 0, sizeof aString);
		memset(&aStringCopy[0], 0, sizeof aStringCopy);

		// 読み込んだ行の文字列判定
		fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
		pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

		if (strstr(&aStringCopy[0], MONKYBARSET) != NULL)
		{ // MONKYBARSETを読み込んだ
			while (1)
			{
				// 文字列のクリア
				memset(&aString[0], 0, sizeof aString);
				memset(&aStringCopy[0], 0, sizeof aStringCopy);

				// 読み込んだ行の文字列判定
				fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
				pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

				if (strstr(&aStringCopy[0], NUM) != NULL)
				{ // NUMを読み込んだ
					nNum = pLoadScripts->LoadInt(&aStringCopy[0]);
				}
				if (strstr(&aStringCopy[0], POS) != NULL)
				{ // POSを読み込んだ
					pos = pLoadScripts->LoadVector3(&aStringCopy[0]);
					CMonkyBarEvent::Create(pos, nNum);
				}
				if (strstr(&aStringCopy[0], END_MONKYBARSET) != NULL)
				{ // END_MONKYBARSETを読み込んだ
					bLoadEnd = true;
					break;
				}
			}
		}
	} while (bLoadEnd == false);

	// ファイルを閉じる
	fclose(pFile);

	// スクリプト破棄
	SAFE_DELETE_SINGULAR(pLoadScripts);
}