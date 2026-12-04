#pragma once


namespace Engine
{
    class Component;

    template<class T, class... Args>
    unique_ptr<T> CreateComponent(Args&&... args)
    {
        static_assert(is_base_of<Component, T>::value, "T must derive from Component");
        return make_unique<T>(forward<Args>(args)...);
    }

	template<class T>
	void ResetRef(unique_ptr<T>& object) { object.reset(); }

	template<class T>
	void ResetRef(shared_ptr<T>& object) { object.reset(); }

	template<class T>
	void ResetRef(ComPtr<T>& object) { object.Reset(); }


	// 템플릿은 기능의 정해져있으나 자료형은 정해져있지 않은 것
	// 기능을 인스턴스화 하기 위하여 만들어두는 틀

	template<typename T>
	void	SafeDelete(T& Pointer)
	{
		if (nullptr != Pointer)
		{
			delete Pointer;
			Pointer = nullptr;
		}
	}

	template<typename T>
	void	SafeDeleteArray(T& Pointer)
	{
		if (nullptr != Pointer)
		{
			delete[] Pointer;
			Pointer = nullptr;
		}
	}

	template<typename T>
	unsigned int SafeAddRef(T& pInstance)
	{
		unsigned int		iRefCnt = 0;

		if (nullptr != pInstance)
			iRefCnt = pInstance->AddRef();

		return iRefCnt;
	}

	template<typename T>
	unsigned int SafeRelease(T& pInstance)
	{
		unsigned int		iRefCnt = 0;

		if (nullptr != pInstance)
		{
			iRefCnt = pInstance->Release();

			if (0 == iRefCnt)
				pInstance = nullptr;
		}

		return iRefCnt;
	}



}

