//==========================================
// 
// fog処理[fog.h]
// Author : Kajino Hiyori
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "fog.h"
#include "manager.h"
#include "renderer.h"

//=============================
// マクロ定義
//=============================
#define START_FOG	(0.0f)	// fog開始位置
#define END_FOG		(5000.0f)	// fog終着位置

//=============================
// コンストラクタ
//=============================
CFog::CFog()
{ // 値のクリア
	m_fStart = 0.0f;	// 開始値
	m_fEnd = 0.0f;	// 終了
	m_col = COLOR_WHITE;	// 色
	m_bEnable = false;	// 使用状態
	m_bEnableAll = false;	// 全体でのfogの使用状態
}

//=============================
// デストラクタ
//=============================
CFog::~CFog()
{

}

//=============================
// 初期化処理
//=============================
HRESULT CFog::Init(void)
{
	m_fStart = START_FOG;
	m_fEnd = END_FOG;
	m_col = COLOR_WHITE;	// 色
	m_bEnable = false;
	return S_OK;
}

//=============================
// 終了処理
//=============================
void CFog::Uninit(void)
{
}

//=============================
//	fogの切り替え処理
//=============================
void CFog::SetEnable(bool bEnable)
{
	if (bEnable == m_bEnable) return;

	if (m_bEnableAll == false)
	{
		m_bEnable = false;
		return;
	}

	LPDIRECT3DDEVICE9 pDevice = CManager::GetRenderer()->GetDevice();
	if (bEnable == true)
	{// オンにする
		m_bEnable = true;
		pDevice->SetRenderState(D3DRS_FOGENABLE, TRUE);
	}
	else if (bEnable == false)
	{// オフにする
		m_bEnable = false;
		pDevice->SetRenderState(D3DRS_FOGENABLE, FALSE);
	}
}

//=============================================================================
//	霧の設定処理 [色 / 開始位置 / 終了位置 ]
//=============================================================================
void CFog::Set(float fStart, float fEnd, D3DXCOLOR col)
{
	if (m_bEnableAll == false) return;

	m_fStart = fStart;
	m_fEnd = fEnd;
	m_col = col;

	LPDIRECT3DDEVICE9 pDevice = CManager::GetRenderer()->GetDevice();
	// 霧の設定
	pDevice->SetRenderState(D3DRS_FOGCOLOR, m_col);
	pDevice->SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_LINEAR);

	pDevice->SetRenderState(D3DRS_FOGSTART, *(LPDWORD)(&m_fStart));
	pDevice->SetRenderState(D3DRS_FOGEND, *(LPDWORD)(&m_fEnd));
}