#pragma once

namespace Engine
{
#ifndef			SHOW_ERROR_MESSAGE
#define			SHOW_ERROR_MESSAGE(_message)			MessageBox(NULL, TEXT(_message), L"System Message", MB_OK)
#endif



#ifdef	ENGINE_EXPORTS
#define ENGINE_API		_declspec(dllexport)
#else
#define ENGINE_API		_declspec(dllimport)
#endif	

#define DISABLE_COPY(CLASSNAME)											\
			private:												\
			CLASSNAME(const CLASSNAME&) = delete;					\
			CLASSNAME& operator = (const CLASSNAME&) = delete;		

#define DECLARE_SINGLETON_ACCESS(CLASSNAME)								\
			DISABLE_COPY(CLASSNAME)										\
			private:												\
			static CLASSNAME*	instance;						\
			public:													\
			static CLASSNAME*	GetInstance( void );				\
			static unsigned int DestroyInstance( void );			

#define DEFINE_SINGLETON_ACCESS(CLASSNAME)								\
			CLASSNAME*	CLASSNAME::instance = nullptr;			\
			CLASSNAME*	CLASSNAME::GetInstance( void )	{			\
			if(nullptr == instance) {							\
				instance = new CLASSNAME;						\
				}													\
				return instance;									\
			}														\
			unsigned int CLASSNAME::DestroyInstance( void ) {		\
				unsigned int iRefCnt = {0};							\
				if (nullptr != instance) {						\
				iRefCnt = instance->Release();					\
				if(0 == iRefCnt)									\
					instance = nullptr;							\
				}													\
				return iRefCnt;										\
			}
}

