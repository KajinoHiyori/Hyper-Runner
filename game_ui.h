//========================================================
// 
// GameUI処理[game_ui.h]
// Author : Kajino Hiyori
//
//========================================================
#ifndef _GAME_UI_H_
#define	_GAME_UI_H_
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
class CPolygon3D;	// ポリゴン情報

//=============================
// ゴールクラス
//=============================
class CGameUI : public CObject
{
public:
	typedef enum
	{
		TYPE_WALLRUN = 0,	// 壁走り
		TYPE_PENDULUM,		// 振り子
		TYPE_MONKYBAR,		// 雲梯
		TYPE_BOUND,			// バウンドブロック
		TYPE_MOVE,			// 移動
		TYPE_MAX
	}TYPE;

	CGameUI(CObject::PRIORITY priority = CObject::PRIORITY_UI);
	~CGameUI();
	static CGameUI* Create();
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}

private:
	CPolygon3D* m_apUI[TYPE_MAX];	// ポリゴン情報
	static const char* m_apTexturePath[TYPE_MAX];	// テクスチャ情報
};

#endif