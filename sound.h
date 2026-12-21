//===========================================================================================
//
// サウンド処理 [sound.h]
// Author : Kajino Hiyori
//
//===========================================================================================
#ifndef _SOUND_H_
#define _SOUND_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"

//=============================
// サウンドクラス
//=============================
class CSound
{
public:
	// サウンドの種類
	typedef enum
	{
		BGM_TITLE = 0,		// TITLE
		BGM_GAME,			// GAME
		BGM_GAMEOVER,		// GAMEOVER
		BGM_GAMECLEAR,		// GAMECLEAR
		SE_JUMP,			// jump
		SE_LAND,			// land
		SE_PENDULUM,		// pemdulum
		SE_WALLRUN,			// wallrun
		SE_CONVEYOR,		// conveyor
		SE_MONKYBAR,		// monkybar
		SE_SELECT,			// select
		SE_ENTER,			// enter
		SOUND_LABEL_MAX,
	} SOUND_LABEL;

	// サウンド構造体
	typedef struct
	{
		const char* pFilename;	// ファイル名
		int nCntLoop;			// ループカウント
	} SOUNDINFO;

	CSound();
	~CSound();
	HRESULT Init(HWND hWnd);
	void Uninit(void);
	HRESULT Play(SOUND_LABEL label);
	void Stop(SOUND_LABEL label);
	void Stop(void);

private:
	HRESULT CheckChunk(HANDLE hFile, DWORD format, DWORD* pChunkSize, DWORD* pChunkDataPosition);
	HRESULT ReadChunkData(HANDLE hFile, void* pBuffer, DWORD dwBuffersize, DWORD dwBufferoffset);
	IXAudio2* m_pXAudio2 = NULL;								// XAudio2オブジェクトへのインターフェイス
	IXAudio2MasteringVoice* m_pMasteringVoice = NULL;			// マスターボイス
	IXAudio2SourceVoice* m_apSourceVoice[SOUND_LABEL_MAX] = {};	// ソースボイス
	BYTE* m_apDataAudio[SOUND_LABEL_MAX] = {};					// オーディオデータ
	DWORD m_aSizeAudio[SOUND_LABEL_MAX] = {};					// オーディオデータサイズ
	static SOUNDINFO m_aSoundInfo[SOUND_LABEL_MAX];					// サウンド構造体
};

//=============================
// マクロ定義
//=============================
#define NUM_CORNSOUND	((int)(CSound::SOUND_LABEL_MAX - CSound::SE_ENTER - 1))	// コーンの音数

#endif
