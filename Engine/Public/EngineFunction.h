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
}
