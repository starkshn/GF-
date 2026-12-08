#pragma once
#include "GameObject.h"

// 클라에서 만든 UI용 객체들의 부모가 되는 클래스이다.
// 직교 투영을 위한 데이터와 기능을 가지고 있다.

namespace Engine
{

	class ENGINE_API UIObject abstract : public GameObject
	{
	public:
		typedef struct ui_desc : GameObject::GAMEOBJECT_DESC
		{
			_float	fSX, fSY, fSSizeX, fSSizeY;
		} UI_OBJECT_DESC;
		UIObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		UIObject(const UIObject& Prototype);
		~UIObject() override;
		virtual shared_ptr<GameObject>	Clone(void* pArg) abstract;
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		void							SetDepth(_uint iDepth) { depth = iDepth; }
		_uint							GetDepth() { return depth; }

	protected:
		_float							sx, sy, sSizeX, sSizeY;
		_float4x4						viewMatrix{}, projMatrix{};
		_uint							depth = 0;
	};

}
