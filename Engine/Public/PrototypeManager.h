#pragma once

#include "BaseObject.h"
#include "Shader.h"
#include "Texture.h"
#include "VIBufferRect.h"
#include "VIBufferTerrain.h"
#include "VIBufferSkyBox.h"
#include "VIBufferParticleInstance.h"
#include "VIBufferParticleRect.h"
#include "VIBufferParticlePoint.h"
#include "VIBufferTrail.h"

#include "BoundingAABB.h"
#include "BoundingOBB.h"
#include "SphereBounds.h"

/* 원형객체들을 레벨별로 관리하겠다.*/
/* 특정 레벨에서 복제할 필요가 없는 원형들은 삭제하겠다. */
/* 지정한 객체를 복제하여 리턴한다. */

namespace Engine
{

	class BaseObject;
	class GameObject;

	class ENGINE_API PrototypeManager final : public BaseObject
	{
	public:
		PrototypeManager();
		DISABLE_COPY(PrototypeManager)

	public:
		HRESULT											Initialize(_uint iNumLevels);
		HRESULT											AddPrototype(_uint iLevelIndex, const _wstring& strPrototypeTag, unique_ptr<Component> pPrototype);
		shared_ptr<GameObject>							CloneGameObject(_uint levelIndex, const _wstring& tag, void* arg);
		HRESULT											AddPrototype(_uint levelIndex, const _wstring& tag, const shared_ptr<GameObject>& prototype);
		unique_ptr<Component>							CloneComponent(_uint levelIndex, const _wstring& tag, void* arg);
		void											Clear(_uint iLevelIdx);

	private:
		vector<map<_wstring, shared_ptr<GameObject>>>	objectPrototypes;
		_uint											numLevels = { 0 };

		// 클라에 레벨이 몇개 존재 할지 모르기 때문에 std::map<>* 타입으로 선언해준다.
		vector<map<_wstring, unique_ptr<Component>>>	prototypes;

	private:
		Component*										FindComponentPrototype(_uint iLevelIndex, const _wstring& strPrototypeTag);

	public:
		static unique_ptr<PrototypeManager>				Create(_uint iNumLevels);
		~PrototypeManager() override;
	};

}