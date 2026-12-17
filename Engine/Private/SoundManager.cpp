#include "SoundManager.h"


SoundManager::SoundManager() : update(0)
{
	for (auto& channel : channelArr)
		channel = nullptr;
}

HRESULT SoundManager::Ready_SoundMgr()
{
	// The map tool shares this DLL but has no sound assets.
	if (_access("../Bin/Resources/Sounds", 0) != 0)
		return S_OK;

	// 사운드를 담당하는 대표객체를 생성하는 함수
	if (FMOD_System_Create(&system) != FMOD_OK)
		return E_FAIL;

	// 1. 시스템 포인터, 2. 사용할 가상채널 수 , 초기화 방식)
	if (FMOD_System_Init(system, 64, FMOD_INIT_NORMAL, NULL) != FMOD_OK)
		return E_FAIL;

	if (FMOD_System_CreateChannelGroup(system, "Master", &masterGroup) != FMOD_OK)
		return E_FAIL;

	if (FAILED(LoadSoundFile()))
	{
		SHOW_ERROR_MESSAGE("Load Sound File Failed");
		return E_FAIL;
	}
	id = SOUND_EFFECT0;

	return S_OK;
}

void SoundManager::PlaySoundEffect(const TCHAR* pSoundKey, float fVolume)
{
	map<wstring, FMOD_SOUND*>::iterator iter;

	// iter = find_if(m_mapSound.begin(), m_mapSound.end(), CTag_Finder(pSoundKey));
	iter = find_if(mapSound.begin(), mapSound.end(),
		[&](auto& iter)->bool
		{
			return !lstrcmp(pSoundKey, iter.first.c_str());
		});

	if (iter == mapSound.end())
		return;

	if (FMOD_System_PlaySound(system, iter->second, masterGroup, FALSE, &channelArr[id]) != FMOD_OK)
		return;

	FMOD_Channel_SetVolume(channelArr[id], fVolume);

	FMOD_System_Update(system);

	int iCID = (int)id + 1;
	if (iCID == SOUND0)
		iCID = 0;
	id = (CHANNELID)iCID;
}

void SoundManager::PlayBGM(const TCHAR* pSoundKey, float fVolume)
{
	map<wstring, FMOD_SOUND*>::iterator iter;

	// iter = find_if(m_mapSound.begin(), m_mapSound.end(), CTag_Finder(pSoundKey));
	iter = find_if(mapSound.begin(), mapSound.end(), [&](auto& iter)->bool
		{
			return !lstrcmp(pSoundKey, iter.first.c_str());
		});

	if (iter == mapSound.end())
		return;

	if (FMOD_System_PlaySound(system, iter->second, masterGroup, FALSE, &channelArr[SOUND_BGM]) != FMOD_OK)
		return;
	FMOD_Channel_SetMode(channelArr[SOUND_BGM], FMOD_LOOP_NORMAL);
	FMOD_Channel_SetVolume(channelArr[SOUND_BGM], fVolume);
	FMOD_System_Update(system);
	bgmVolume = fVolume;
	update = 0;
}

void SoundManager::PlayBGM(const TCHAR* pSoundKey, float fVolume, int iUpdate)
{
	map<wstring, FMOD_SOUND*>::iterator iter;

	// iter = find_if(m_mapSound.begin(), m_mapSound.end(), CTag_Finder(pSoundKey));
	iter = find_if(mapSound.begin(), mapSound.end(), [&](auto& iter)->bool
		{
			return !lstrcmp(pSoundKey, iter.first.c_str());
		});

	if (iter == mapSound.end())
		return;

	if (FMOD_System_PlaySound(system, iter->second, masterGroup, FALSE, &channelArr[SOUND_BGM]) != FMOD_OK)
		return;
	FMOD_Channel_SetMode(channelArr[SOUND_BGM], FMOD_LOOP_NORMAL);
	FMOD_Channel_SetVolume(channelArr[SOUND_BGM], fVolume);
	FMOD_System_Update(system);
	bgmVolume = fVolume;
	update = iUpdate;
}

_uint SoundManager::Get_NowEffectID()
{
	_int iNowID = (int)id-1;
	if (iNowID < 0)
		iNowID = (int)SOUND0 - 1;
	return iNowID;
}

void SoundManager::Resume()
{
	update = 1;
	FMOD_BOOL bPlay = FALSE;

	FMOD_Channel_SetPaused(channelArr[SOUND_BGM], false);

}

void SoundManager::Pause()
{
	update = 2;
}

void SoundManager::StopSound(_uint eID)
{
	FMOD_Channel_Stop(channelArr[eID]);
}

void SoundManager::StopBGM()
{
	FMOD_Channel_Stop(channelArr[SOUND_BGM]);

}

void SoundManager::StopAll()
{
	for (int i = 0; i < MAXCHANNEL; ++i)
		FMOD_Channel_Stop(channelArr[i]);
}

void SoundManager::SetBGMVolume(float fVolume)
{
	FMOD_Channel_SetVolume(channelArr[SOUND_BGM], fVolume);

	FMOD_System_Update(system);
}

void SoundManager::SetBGMPitch(float fPitch)
{
	FMOD_Channel_SetPitch(channelArr[SOUND_BGM], fPitch);
}

void SoundManager::UpdateBGM(const _float& fTimeDelta, const _float& fSpeed)
{
	FMOD_BOOL bPlay(false);

	if (update)
	{
		if (1 == update)
		{
			bgmVolume += fTimeDelta * fSpeed;
			if (0.6f < bgmVolume)
			{
				bgmVolume = 0.6f;
				update = 0;
			}
			FMOD_Channel_SetVolume(channelArr[SOUND_BGM], bgmVolume);
			FMOD_System_Update(system);

		}
		else
		{
			bgmVolume -= fTimeDelta * fSpeed;
			if (0.f > bgmVolume)
			{
				bgmVolume = 0.f;
				update = 0;
				FMOD_Channel_SetPaused(channelArr[SOUND_BGM], false);

			}
			else
			{
				FMOD_Channel_SetVolume(channelArr[SOUND_BGM], bgmVolume);
				FMOD_System_Update(system);
			}

		}
	}

}

void SoundManager::SetBGM(int iUpdate)
{
	update = iUpdate;
}

HRESULT SoundManager::LoadSoundFile()
{
	// _finddata_t : <io.h>에서 제공하며 파일 정보를 저장하는 구조체
	__finddata64_t fd;

	// _findfirst : <io.h>에서 제공하며 사용자가 설정한 경로 내에서 가장 첫 번째 파일을 찾는 함수
	intptr_t  handle = _findfirsti64("../Bin/Resources/Sounds/*.*", &fd);

	if (handle == -1)
		return E_FAIL;

	int iResult = 0;

	char szCurPath[128] = "../Bin/Resources/Sounds/";	 // 상대 경로
	char szFullPath[128] = "";


	while (iResult != -1)
	{
		strcpy_s(szFullPath, szCurPath);

		// "../Sound/" + "Success.wav"
		strcat_s(szFullPath, fd.name);
		// "../Sound/Success.wav"

		FMOD_SOUND* pSound = nullptr;

		FMOD_RESULT eRes = FMOD_System_CreateSound(system, szFullPath, FMOD_DEFAULT, 0, &pSound);

		if (eRes == FMOD_OK)
		{
			int iLength = strlen(fd.name) + 1;

			auto pSoundKeyStorage = make_unique<TCHAR[]>(iLength);
			TCHAR* pSoundKey = pSoundKeyStorage.get();
			ZeroMemory(pSoundKey, sizeof(TCHAR) * iLength);

			// 아스키 코드 문자열을 유니코드 문자열로 변환시켜주는 함수
			MultiByteToWideChar(CP_ACP, 0, fd.name, iLength, pSoundKey, iLength);

			mapSound.emplace(pSoundKey, pSound);
		}
		//_findnext : <io.h>에서 제공하며 다음 위치의 파일을 찾는 함수, 더이상 없다면 -1을 리턴
		iResult = _findnexti64(handle, &fd);
	}

	FMOD_System_Update(system);

	_findclose(handle);
	return S_OK;
}

unique_ptr<SoundManager> SoundManager::Create()
{
	auto pInstance = make_unique<SoundManager>();

	if (FAILED(pInstance->Ready_SoundMgr()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CSoundManager");
		return nullptr;
	}

	return pInstance;
}

SoundManager::~SoundManager()
{
	for (auto& Mypair : mapSound)
	{
		FMOD_Sound_Release(Mypair.second);
	}
	mapSound.clear();

	if (system)
	{
		FMOD_System_Close(system);
		FMOD_System_Release(system);
	}
}