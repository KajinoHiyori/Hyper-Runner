//========================================================
// 
// ステージ管理処理[stagemanager.h]
// Author : Kajino Hiyori
//
//========================================================
#ifndef _STAGE_MANAGER_H_
#define	_STAGE_MANAGER_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"

//=============================
// マクロ定義
//=============================
//=============================
// 前方宣言
//=============================

//=============================
// ステージ管理クラス
//=============================
class CStageManager : public CObject
{
public:
	// フェーズ管理
	typedef enum
	{
		PHASE_00 = 0,	// phase00
		PHASE_01,		// phase01
		PHASE_02,		// phase02
		PHASE_03,		// phase03
		PHASE_04,		// phase04
		PHASE_05,		// phase05
		STATE_MAX
	}PHASE;

	CStageManager(CObject::PRIORITY priority = CObject::PRIORITY_EVENTS);
	~CStageManager();
	static CStageManager* Create(void);
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}
	void SetPhase(PHASE phase) { m_phase = phase; }
	PHASE GetPhase(void) { return m_phase; }
	void DispSetter(void);
	void DispManager(void);
	D3DXVECTOR3 GetPosPhaseStart(void);
	D3DXVECTOR3 GetPosPhaseEnd(void);

private:
	void UpdatePhase(void);
	void UpdateNumEffect(void);
	int Judgement(float fPosZ);
	template <class T> void DispFlag(T* pObject);
	PHASE m_phase;	// フェーズ
	int m_nNumPhase;	// フェーズ数
};

#endif