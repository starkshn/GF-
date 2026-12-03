#pragma once
#include "ClientDefines.h"
#include "Trigger.h"


namespace Client
{

class InterTrigger : public Trigger
{
public:
	enum INTER_TYPE { INTER_MOVE, INTER_NONE, };

public:
	typedef struct inter_trigger_desc : public TRIGGER_DESC
	{
		
		INTER_TYPE eInterType;

	} INTER_TRIGGER_DESC;

protected:
	InterTrigger(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	InterTrigger(const InterTrigger& Prototype);
	virtual ~InterTrigger() = default;

public:
	virtual HRESULT			InitializePrototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual void			PriorityUpdate(_float fTimeDelta) override;
	virtual void			Update(_float fTimeDelta) override;
	virtual void			LateUpdate(_float fTimeDelta) override;
	virtual HRESULT			Render() override;

public:
	INTER_TYPE				GetInterType() { return interType; }

protected:
	INTER_TYPE				interType = INTER_NONE;

private:
	virtual HRESULT			ReadyComponents() override;
	virtual HRESULT			ReadyComponents(void* pArg) override;

public:
	virtual void			Free() override;
	
};

}