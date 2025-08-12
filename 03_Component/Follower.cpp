#include "Follower.h"

#include "..\02_Scene\GameObject.h"
#include "..\03_Component\Transform.h"

Follower::Follower(GameObject* owner, GameObject* target)
	: _target(target)
{
	_owner = owner;
}

void Follower::Update(void)
{
	if (_owner == nullptr || _target == nullptr)
	{
		return;
	}

	DirectX::XMFLOAT3 pos = _target->GetTransform()->GetPosition();
	_owner->GetTransform()->SetPosition(pos);
}
