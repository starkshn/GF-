#pragma once

#include "ClientDefines.h"
#include "AlphaObject.h"

namespace Engine
{

	class Shader;
	class Texture;
	class VIBufferRect;
	class Model;

}
namespace Client
{

	class Effect abstract : public AlphaObject
	{
	public:
		typedef struct effect_desc : public GameObject::GAMEOBJECT_DESC
		{
			_bool	bUseFrameEffect;
			_float	fMaxLifeTime;
		} EFFECT_DESC;

	public:
		Effect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		Effect(const Effect& Prototype);

	public:
		virtual HRESULT			InitializePrototype() override;
		virtual HRESULT			Initialize(void* pArg) override;
		virtual void			PriorityUpdate(_float fTimeDelta) override;
		virtual void			Update(_float fTimeDelta) override;
		virtual void			LateUpdate(_float fTimeDelta) override;
		virtual HRESULT			Render() override;

	public:
		_bool					IsActive() { return active; }
		void					Active() { active = true; }
		void					DeActive() { active = false; }
		void					ForceDeActive();

		void					Move() { move = true; }
		void					StopMove() { move = false; }
		void					SetMoveDir(_fvector vDir) { moveDir = vDir; }

	public:
		void					SetOwner(GameObject* pOwner) { owner = pOwner ? pOwner->weak_from_this() : weak_ptr<GameObject>{}; }
		shared_ptr<GameObject>	GetOwner() { return owner.lock(); }

	protected:
		void					BillBoard();

	protected:
		_float					frame = 0.f;
		_bool					useFrameEffect = false;
	
		_float					maxLifeTime = 0.f;
		_float					curLifeTime = 0.f;
		_float					accLifeTime = 0.f;
		_bool					active = false;

	protected:
		_bool					move = false;
		_vector					moveDir;

		weak_ptr<GameObject>	owner;

	protected:
		_float					maxScale = 16.f;
		_float					accScale = 0.f;
		_float					sp = 50.f;

	protected:
		Shader*					shaderCom = nullptr;
		Texture*				textureCom = nullptr;
		VIBufferRect*			viBufferCom = nullptr;
		Model*					modelCom = nullptr;

		Texture*				textureDiffuseCom = nullptr;
		Texture*				textureNoiseCom = nullptr;



	private:
		virtual HRESULT			ReadyComponents() abstract;
		virtual HRESULT			BindShaderResources() abstract;

	public:
		~Effect() override;
	};

}