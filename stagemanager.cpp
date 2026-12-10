//========================================================
// 
// ステージ管理処理[stagemanager.h]
// Author : Kajino Hiyori
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "stagemanager.h"
#include "shutter.h"
#include "manager.h"
#include "scene.h"
#include "game.h"
#include "camera.h"
#include "player.h"
#include "debugproc.h"
// 表示をフェーズごとに管理=============================
#include "field.h"
#include "block.h"
#include "factory.h"
#include "wallrun.h"
#include "monkybarevent.h"

//=============================
// マクロ定義
//=============================
#define NUM_PHASE	(10)	// フェーズ総数
#define PHASE_SPACE	(5000.0f)	// フェーズ間の間隔
#define PHASE_POS(z)	(D3DXVECTOR3(0.0f, -40.0f, -5000.0f + (z) * PHASE_SPACE))	// フェーズ切り替えライン

//=============================
// コンストラクタ
//=============================
CStageManager::CStageManager(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	m_phase = PHASE_00;	// フェーズ
	m_nNumPhase = 0;	// フェーズ数
}

//=============================
// デストラクタ
//=============================
CStageManager::~CStageManager()
{

}

//=============================
// StageManager生成処理
//=============================
CStageManager* CStageManager::Create(void)
{
	CStageManager* pStageManager = NULL;	// オブジェクトへのポインタを用意
	if (pStageManager == NULL)
	{ // NULLが設定できている場合
		pStageManager = new CStageManager;
		if (pStageManager != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pStageManager->Init();

			return pStageManager;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CStageManager::Init(void)
{
	// 初期化
	SetType(CObject::TYPE_STAGEMANAGER);
	m_nNumPhase = NUM_PHASE;
	for (int nCntPhase = 0; nCntPhase < NUM_PHASE; nCntPhase++)
	{ // シャッター[境目を用意]
		CShutter::Create(PHASE_POS(nCntPhase));
	}

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CStageManager::Uninit(void)
{
}

//=============================
// 更新処理
//=============================
void CStageManager::Update(void)
{
	if (CManager::GetMode() != CScene::MODE_GAME) return;
	CPlayer* pPlayer = static_cast<CGame*>(CManager::GetScene())->GetPlayer();
	if (pPlayer == NULL) return;
	float fPosZ = pPlayer->GetPosition().z;
	if (fPosZ >= PHASE_POS((int)m_phase).z)
	{
		m_phase = (PHASE)(m_phase + 1);
	}

	CManager::GetDebugProc()->Print("m_phase = %d\n", m_phase);
}

//=============================
// 描画処理
//=============================
void CStageManager::Draw(void)
{
}

//=============================
// オブジェクトの描画管理処理
//=============================
void CStageManager::DispSetter(void)
{
	// 各オブジェクトへのポインタ
	CField* pField = NULL;
	CBlock* pBlock = NULL;
	CFactory* pFactory = NULL;
	CShutter* pShutter = NULL;
	CWallRun* pWallRun = NULL;
	CMonkyBarEvent* pMonkybarEvent = NULL;

	for (int nCntPriority = 0; nCntPriority < MAX_PRIORITYS; nCntPriority++)
	{
		CObject* pObject = GetTop(nCntPriority);	// 先頭アドレスを取得

		while (pObject != NULL)
		{ // 次のオブジェクトがある限りループ
			CObject* pObjectNext = pObject->GetNext();	// 次のオブジェクトへのポインタを設定

			switch (pObject->GetType())
			{
			case CObject::TYPE_FIELD:	// フィールド
				pField = static_cast<CField*>(pObject);
				pField->SetDispIdx(Judgement(pField->GetPosition().z - pField->GetDepth()));
				break;

			case CObject::TYPE_BLOCK:	// ブロック
				pBlock = static_cast<CBlock*>(pObject);
				pBlock->SetDispIdx(Judgement(pBlock->GetPosition().z - pBlock->GetVtxMax().z));
				break;

			case CObject::TYPE_FACTORY:	// 工場
				pFactory = static_cast<CFactory*>(pObject);
				pFactory->SetDispIdx(Judgement(pFactory->GetPosition().z - FACTORY_SIZE));
				break;

			case CObject::TYPE_SHUTTER:	// シャッター
				pShutter = static_cast<CShutter*>(pObject);
				pShutter->SetDispIdx(Judgement(pShutter->GetPosition().z));
				break;

			case CObject::TYPE_WALLRUN:	// 走れる壁
				pWallRun = static_cast<CWallRun*>(pObject);
				pWallRun->SetDispIdx(Judgement(pWallRun->GetPosition().z - pWallRun->GetVtxMax().z));
				break;

			case CObject::TYPE_MONKYBAREVENT:	// 雲梯管理
				pMonkybarEvent = static_cast<CMonkyBarEvent*>(pObject);
				pMonkybarEvent->SetDispIdx(Judgement(pMonkybarEvent->GetFront()));
				break;

			default:
				break;
			}
			pObject = pObjectNext;	// NULL判定を行う

		}
	}
}

//=============================
// 表示フラグ管理処理
//=============================
void CStageManager::DispManager(void)
{
	int nIdx = -1;

	for (int nCntPriority = 0; nCntPriority < MAX_PRIORITYS; nCntPriority++)
	{
		CObject* pObject = GetTop(nCntPriority);	// 先頭アドレスを取得

		while (pObject != NULL)
		{ // 次のオブジェクトがある限りループ
			CObject* pObjectNext = pObject->GetNext();	// 次のオブジェクトへのポインタを設定

			switch (pObject->GetType())
			{
			case CObject::TYPE_FIELD:	// フィールド
				// 表示管理
				DispFlag(static_cast<CField*>(pObject));
				break;

			case CObject::TYPE_BLOCK:	// ブロック
				// 表示管理
				DispFlag(static_cast<CBlock*>(pObject));
				break;

			case CObject::TYPE_FACTORY:	// 工場
				// 表示管理
				DispFlag(static_cast<CFactory*>(pObject));
				break;

			case CObject::TYPE_SHUTTER:	// シャッター
				// 表示管理
				DispFlag(static_cast<CShutter*>(pObject));
				break;

			case CObject::TYPE_WALLRUN:	// 走れる壁
				// 表示管理
				DispFlag(static_cast<CWallRun*>(pObject));
				break;

			case CObject::TYPE_MONKYBAREVENT:	// 雲梯管理
				// 表示管理
				DispFlag(static_cast<CMonkyBarEvent*>(pObject));
				break;

			default:
				break;
			}
			pObject = pObjectNext;	// NULL判定を行う

		}
	}
}

//=============================
// 表示インデックス管理
//=============================
int CStageManager::Judgement(float fPosZ)
{
	for (int nCntPhase = 0; nCntPhase < m_nNumPhase; nCntPhase++)
	{
		float f = PHASE_POS(nCntPhase).z;
		if (PHASE_POS(nCntPhase).z >= fPosZ) return nCntPhase;
	}

	return m_nNumPhase;
 }

//=============================
// 表示フラグ管理
//=============================
template <class T> void CStageManager::DispFlag(T* pObject)
{
	T* pClass =  pObject = static_cast<T*>(pObject);
	int nIdx = pClass->GetDispIdx();
	if (nIdx + 1 == m_phase || nIdx == m_phase || nIdx - 1 == m_phase)
	{
		pClass->SetDisp(true);
	}
	else
	{
		pClass->SetDisp(false);
	}
}