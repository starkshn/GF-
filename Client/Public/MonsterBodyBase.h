#pragma once
#include "ClientDefines.h"
#include "StateObjectBody.h"
#include "Model.h"
#include "MonsterBase.h"

namespace Engine
{

class Shader;
class Texture;

}
namespace Client
{

class MonsterBodyBase : public StateObjectBody
{
protected:
	MonsterBodyBase(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	MonsterBodyBase(const MonsterBodyBase& Prototype);
	virtual ~MonsterBodyBase() = default;

public:
	virtual HRESULT				InitializePrototype() override;
	virtual HRESULT				Initialize(void* pArg) override;
	virtual void				PriorityUpdate(_float fTimeDelta) override;
	virtual void				Update(_float fTimeDelta) override;
	virtual void				LateUpdate(_float fTimeDelta) override;
	virtual HRESULT				Render() override;

protected:
	virtual void				InitializeAnimNameAndIndex() {};

protected:
	virtual void				SetPlayAnimation(_uint iState) final;
	virtual void				ChangeAnimation(_uint iState, _uint iCurrentModelIndex = 0) final;
	virtual void				ChangeAnimation(_uint iFrom, _uint iTo, _uint iCurrentModelIndex = 0) final;
	virtual void				ChangeAnimationByAnimIndex(_uint iFrom, _uint iTo, _uint iCurrentModelIndex = 0) override;
	virtual void				AnimationEnd(_uint iCurrentModelIndex = 0) {};

protected:
	virtual void				ChangeAnimationWhenEnd(_uint iCurrentModelIndex = 0) final;
	virtual void				ChangeAnimationWhenPlaying(_uint iState, _uint iCurrentModelIndex = 0) final;
	virtual void				ChangeAnimationImmediately(_uint iState, _uint iCurrentModelIndex = 0) final;
	virtual void				ChangeAnimationInterpolation(_uint iCurrentModelIndex = 0) final;

public:
	virtual string				GetAnimationNameByState(_uint iState) override;
	
protected:
	virtual void				FindAlertPoint(_uint iMonsterState, _uint iState, string strCompAnimName, string AlertPointName) override;

public:
	void						StartNoise() { noiseStart = true; }
	virtual void				EndNoise() {}

protected:
	void						ResetAlertCnt(_uint iCurrentEndAnimIdx)
	{
		if (alertCnt[iCurrentEndAnimIdx])
			alertCnt[iCurrentEndAnimIdx] = 0;
	}

protected:
	MonsterBase*				ownerMonster = nullptr;

protected:
	_uint						prevTickState = MonsterBase::MONSTER_STATE::MS_IDLE;
	_int						nextPlayAnimationIndex = 0;

	_uint						prevPlayAnimIndex = 0;


protected:
	Texture*					textureNoiseCom = nullptr;
	_float						noiseMaxTime = 5.f;
	_float						noiseAccTime = 0.f;
	_bool						noiseStart = false;

	_int						alertCnt[30] = {};

private:
	virtual HRESULT				ReadyComponents() override;
	virtual HRESULT				BindShaderResources() override;

public:
	virtual void				Free() override;
};

}