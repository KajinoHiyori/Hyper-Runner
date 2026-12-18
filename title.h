//==========================================
// 
// タイトル処理[title.h]
// Author : Kajino Hiyori
// 
//==========================================
#ifndef _TITLE_H_
#define _TITLE_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "manager.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================
class CPlayer;	// プレイヤークラス
class CTitleUI;	// タイトルUIクラス

//=============================
// タイトルクラス
//=============================
class CTitle : public CScene
{
public:
	CTitle(MODE mode);
	~CTitle();
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);

private:
	static CPlayer* m_pPlayer;	// プレイヤー
	static CTitleUI* m_pTitleUI;	// タイトルUI
};
#endif