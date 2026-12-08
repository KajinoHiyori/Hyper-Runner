//==========================================
// 
// 雲梯処理[wallrun.h]
// Author : Kajino Hiyori
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "wallrun.h"
#include "camera.h"
#include "input.h"
#include "color.h"
#include "debugproc.h"
#include "renderer.h"
#include "texture.h"
#include "scene.h"
#include "game.h"
#include "ranking.h"
#include "effect.h"
#include "field.h"

//=============================
// マクロ定義
//=============================
#define SIZE				(10.0f)	// モデルの基本サイズ
#define FIELD_NORMAL		(D3DXVECTOR3(0.0f, 1.0f, 0.0f))	// フィールド情報
#define NOT_JUMP			(1.35f)	// ジャンプの反転を停止
#define TRANSPOTATION		(10.0f)	// 運搬時の上昇値
#define APPEAR_JUMP			(D3DXVECTOR3(0.0f, 30.0f, 0.0f))	// 出現時の飛び跳ね処理
#define COLOR_SWITCH		(15)	// 点滅間隔
#define COLOR_SWITCH1		(10)	// 点滅間隔
#define APPEAR_TIME			(120)	// 出現時間
#define APPEAR_COLOR		(D3DXCOLOR(1.0f, 1.0f, 1.0f, 0.5f))	// 出現時の点滅色
#define BUMP_DELETE			(3.0f)	// 一定高度以上で削除
#define MARGINE				(0.1f)	// 余白
#define STARCOLOR_CHANGE	(0.05f)	// 色変更
#define DEFCOLOR			(2)			// デフォルト色の設定
#define SHADOW_POS			(D3DXVECTOR3(CObjectX::GetPosition().x, CObjectX::GetPosition().y + 5.0f, CObjectX::GetPosition().z))	// 影の位置
#define RUN_WALKSET				("RUN_WALKSET")		// RUN_WALKSET
#define END_RUN_WALKSET			("END_RUN_WALKSET")	// END_RUN_WALKSET
#define RUN_WALKINFO			("RUN_WALKINFO")		// RUN_WALKINFO
#define END_RUN_WALKINFO		("END_RUN_WALKINFO")	// END_RUN_WALKINFO
#define NUMRUN_WALK				("NUMRUN_WALK")			// NUMRUN_WALK
// ファイルパス
#define RUN_WALKINFO_PATH		("data\\SCRIPTS\\wallrun_info.txt")	// 雲梯情報

//=============================
// 静的メンバ変数宣言
//=============================
int CWallRun::m_nNumAll = 0;
const char* CWallRun::m_pFileName = "data\\MODEL\\parkour\\parkour000.x";

//=============================
// コンストラクタ
//=============================
CWallRun::CWallRun(CObject::PRIORITY priority): CObjectX(priority)
{
	m_nLine = 0;			// 現在いるライン
	m_type = TYPE_LEFT;			// 壁の向き
	m_nStateCounter = 0;		// ステート管理カウンター
	m_fSize = 0.0f;				// サイズ
	m_nDispIdx = -1;		// 表示管理
	m_bDisp = false;		// 表示管理
	m_bStick = false;		// プレイヤーがくっついていたかを判定
	m_nNumAll++;
}

//=============================
// デストラクタ
//=============================
CWallRun::~CWallRun()
{

}

//=============================
// 雲梯生成処理
//=============================
CWallRun* CWallRun::Create(D3DXVECTOR3 pos, TYPE type)
{
	CWallRun* pWallRun = NULL;

	if (pWallRun == NULL)
	{
		pWallRun = new CWallRun;	// インスタンス生成
		
		if (pWallRun != NULL)
		{ // インスタンス生成に成功
			// 雲梯の初期化処理
			pWallRun->Init(pos, type);

			return pWallRun;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}

#define POSX_NORMALIZE	(100.0f)	// 位置の正規化
#define LINE_SPACE		(400.0f)	// 設置ラインの幅
//=============================
// 初期化処理
//=============================
HRESULT CWallRun::Init(D3DXVECTOR3 pos, TYPE type)
{
	// オブジェクトにタイプを指定
	m_type = type;

	if (pos.x == -LINE_SPACE)
	{
		m_nLine = LINE_LEFT;
	}
	else if (pos.x == 0.0f)
	{
		m_nLine = LINE_CENTER;
	}
	else
	{
		m_nLine = LINE_RIGHT;
	}

	D3DXVECTOR3 rot = INIT_D3DVEC3;
	D3DXVECTOR3 pos1 = pos;
	if (m_type == TYPE_LEFT)
	{
		pos1.x -= POSX_NORMALIZE;
	}
	else if (m_type == TYPE_RIGHT)
	{
		pos1.x += POSX_NORMALIZE;
		rot.y = D3DX_PI;
	}
	CObjectX::Init(pos1, rot, m_pFileName);
	CObjectX::SetType(CObject::TYPE_WALLRUN);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CWallRun::Uninit(void)
{
	// 総数の減算
	m_nNumAll--;

	// Xオブジェクトの終了処理
	CObjectX::Uninit();
}

//=============================
// 更新処理
//=============================
void CWallRun::Update(void)
{
	if (m_bDisp == false) return;	// 非表示の場合更新なし
	D3DXVECTOR3 pos = CObjectX::GetPosition();
	CManager::GetDebugProc()->Print("wallrunPos %f, %f, %f\n", pos.x, pos.y, pos.z);
}

//=============================
// 描画処理
//=============================
void CWallRun::Draw(void)
{
	if (m_bDisp == false) return;	// 非表示の場合更新なし
	
	// Xオブジェクトの描画処理
	CObjectX::Draw();
}

//=============================
// プレイヤーとの判定処理
// [エリア内にいる際の列切り替え管理]
//=============================
bool CWallRun::Collision(D3DXVECTOR3 pos)
{
	if (m_bDisp == false) return false;	// 非表示は早期リターン
	D3DXVECTOR3 posWall = CObjectX::GetPosition();
	D3DXVECTOR3 vtxMaxWall = CObjectX::GetVtxMax();
	D3DXVECTOR3 vtxMinWall = CObjectX::GetVtxMin(); 
	if ((posWall.z + vtxMinWall.z <= pos.z && posWall.z + vtxMaxWall.z >= pos.z && pos.x >= posWall.x)		// 左方向に入力
		|| (posWall.z + vtxMinWall.z <= pos.z && posWall.z + vtxMaxWall.z >= pos.z && pos.x <= posWall.x))	// 右方向に入力
	{
		return true;
	}
	return false;
}

//=============================
// プレイヤーとの判定処理
// [外側からぶつかる際の処理]
//=============================
bool CWallRun::Collision(D3DXVECTOR3* pPos, D3DXVECTOR3 posOld, D3DXVECTOR3* pMove, float fMargine)
{
	if (m_bDisp == false) return false;	// 非表示は早期リターン
	D3DXVECTOR3 posWall = CObjectX::GetPosition();
	D3DXVECTOR3 vtxMaxWall = CObjectX::GetVtxMax();
	D3DXVECTOR3 vtxMinWall = CObjectX::GetVtxMin();
	D3DXVECTOR3 posLocal = *pPos;
	D3DXVECTOR3 move = *pMove;
	switch (m_type)
	{
	case TYPE_LEFT:	// 左側にある壁
		if (posWall.x + vtxMinWall.x <= posLocal.x + fMargine 
			&& posWall.x + vtxMinWall.x >= posOld.x + fMargine
			&& posWall.z + vtxMinWall.z <= posLocal.z
			&& posWall.z + vtxMaxWall.z >= posLocal.z)
		{ // 右側からめり込む
			posLocal.x = posWall.x + vtxMinWall.x - fMargine;
			*pPos = posLocal;
			move.x = 0.0f;
			*pMove = move;
			return true;
		}
		break;

	case TYPE_RIGHT:	// 右側にある壁
		if (posWall.x - vtxMinWall.x >= posLocal.x - fMargine
			&& posWall.x - vtxMinWall.x <= posOld.x - fMargine
			&& posWall.z + vtxMinWall.z <= posLocal.z
			&& posWall.z + vtxMaxWall.z >= posLocal.z)
		{ // 左側からめり込む
			posLocal.x = posWall.x - vtxMinWall.x + fMargine;
			*pPos = posLocal;
			move.x = 0.0f;
			*pMove = move;
			return true;
		}
		break;
	}
	
	return false;
}

//=============================
// プレイヤーとの判定処理
// [走れる壁に接地できるかを判定]
//=============================
bool CWallRun::Collision(D3DXVECTOR3 pos, bool bSide, float fMargine)
{
	if (m_bDisp == false) return false;	// 非表示は早期リターン
	if ((bSide == false && m_type == TYPE_LEFT)					// 右に移動しようとしている&&壁が左側に接地されている
		|| (bSide == true && m_type == TYPE_RIGHT))return false;	// 左に移動しようとしている&&壁が右側に設置されている
	
	D3DXVECTOR3 posWall = CObjectX::GetPosition();
	D3DXVECTOR3 vtxMaxWall = CObjectX::GetVtxMax();
	D3DXVECTOR3 vtxMinWall = CObjectX::GetVtxMin();
	
	if ((posWall.z + vtxMinWall.z <= pos.z + fMargine && posWall.z + vtxMaxWall.z >= pos.z - fMargine && pos.x >= posWall.x && bSide == true)
		|| (posWall.z + vtxMinWall.z <= pos.z + fMargine && posWall.z + vtxMaxWall.z >= pos.z - fMargine && pos.x <= posWall.x && bSide == false))
	{
		//m_bStick = true;
		return true;
	}
	return false;
}

//=============================
// プレイヤーとの判定処理
// [壁を走っているかを判定]
//=============================
bool CWallRun::CollisionSide(D3DXVECTOR3* pPos, D3DXVECTOR3 posOld, D3DXVECTOR3* pMove, float fMargine, CPlayer::MOVESTATE moveState)
{
	if (m_bDisp == false) return false;	// 非表示は早期リターン
	if ((moveState == CPlayer::MOVESTATE_WALLRUN_LEFT && m_type == TYPE_RIGHT) || (moveState == CPlayer::MOVESTATE_WALLRUN_RIGHT && m_type == TYPE_LEFT)) return false;
	D3DXVECTOR3 posWall = CObjectX::GetPosition();
	D3DXVECTOR3 vtxMaxWall = CObjectX::GetVtxMax();
	D3DXVECTOR3 vtxMinWall = CObjectX::GetVtxMin();
	D3DXVECTOR3 posLocal = *pPos;
	D3DXVECTOR3 move = *pMove;
	switch (m_type)
	{
	case TYPE_LEFT:	// 左側にある壁
		if (posWall.x >= posLocal.x - fMargine
			&& posWall.z + vtxMinWall.z <= posLocal.z + fMargine
			&& posWall.z + vtxMaxWall.z >= posLocal.z - fMargine)
		{ // 左側からめり込む
			posLocal.x = posWall.x + fMargine;
			*pPos = posLocal;
			move.x = 0.0f;
			*pMove = move;
			return true;
		}
		break;

	case TYPE_RIGHT:	// 右側にある壁
		if (posWall.x <= posLocal.x + fMargine
			&& posWall.z + vtxMinWall.z <= posLocal.z
			&& posWall.z + vtxMaxWall.z >= posLocal.z)
		{ // 右側からめり込む
			posLocal.x = posWall.x - fMargine;
			*pPos = posLocal;
			move.x = 0.0f;
			*pMove = move;
			return true;
		}
		break;
	}

	return false;
}
