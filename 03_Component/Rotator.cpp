#include "Rotator.h"

#include "..\01_Manager\TimeManager.h"
#include "..\02_Scene\GameObject.h"
#include "..\03_Component\Component.h"

Rotator::Rotator(GameObject* owner, TimeManager* timeManager, const DirectX::XMFLOAT3& speed, float* timeScale)
	: _timeManager(timeManager)
	, _speed(speed)
	, _timeScale(timeScale)
{
	_owner = owner;
}

void Rotator::Update(void)
{
	if (_owner == nullptr || _timeManager == nullptr || _timeScale == nullptr)
	{
		return;
	}

	DirectX::XMFLOAT3 rot = _owner->GetTransform()->GetRotation();
	float dt = _timeManager->GetDeltaTime();

	rot.x += _speed.x * *_timeScale * dt;
	rot.y += _speed.y * *_timeScale * dt;
	rot.z += _speed.z * *_timeScale * dt;
	_owner->GetTransform()->SetRotation(rot);
}
