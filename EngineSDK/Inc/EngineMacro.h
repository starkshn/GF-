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
			static unique_ptr<CLASSNAME>	instance;						\
			public:													\
			static CLASSNAME*	GetInstance( void );				\
			static unsigned int DestroyInstance( void );			

#define DEFINE_SINGLETON_ACCESS(CLASSNAME)								\
			unique_ptr<CLASSNAME> CLASSNAME::instance;			\
			CLASSNAME*	CLASSNAME::GetInstance( void )	{			\
			if(nullptr == instance) {							\
				instance = make_unique<CLASSNAME>();						\
				}													\
				return instance.get();									\
			}														\
            unsigned int CLASSNAME::DestroyInstance(void) { \
                ResetRef(instance); \
                return 0; \
            }
}
