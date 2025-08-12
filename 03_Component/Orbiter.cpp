#include "Orbiter.h"

#include <cmath>

#include "..\01_Manager\TimeManager.h"
#include "..\02_Scene\GameObject.h"
#include "..\03_Component\Transform.h"

Orbiter::Orbiter(GameObject* owner, TimeManager* timeManager, GameObject* center, float semiMajorAxis, float eccentricity, float speed, float* timeScale, DirectX::XMFLOAT3 axis, float initialAngle)
	: _timeManager(timeManager)
	, _centerObject(center)
	, _axis(axis)
	, _semiMajorAxis(semiMajorAxis)
	, _eccentricity(eccentricity)
	, _speed(speed)
    , _timeScale(timeScale)
	, _angle(initialAngle)
{
	DirectX::XMStoreFloat3(&_axis, DirectX::XMVector3Normalize(DirectX::XMLoadFloat3(&_axis)));
	_owner = owner;
}

void Orbiter::Update(void)
{
    if (_owner == nullptr || _timeManager == nullptr || _centerObject == nullptr || _timeScale == nullptr)
    {
        return;
    }

    float dt = _timeManager->GetDeltaTime();
    _angle += _speed * *_timeScale * dt;

    float b = _semiMajorAxis * sqrtf(1.0f - _eccentricity * _eccentricity);
    float x = _semiMajorAxis * cosf(_angle);
    float z = b * sinf(_angle);

    DirectX::XMVECTOR offset = DirectX::XMVectorSet(x, 0.f, z, 0.f);

    DirectX::XMVECTOR defaultNormal = DirectX::XMVectorSet(0.f, 1.f, 0.f, 0.f);
    DirectX::XMVECTOR axis = DirectX::XMLoadFloat3(&_axis);
    DirectX::XMVECTOR cross = DirectX::XMVector3Cross(defaultNormal, axis);
    float length = DirectX::XMVectorGetX(DirectX::XMVector3Length(cross));
    if (length > 1e-6f)
    {
        float dot = DirectX::XMVectorGetX(DirectX::XMVector3Dot(defaultNormal, axis));
        float angle = acosf(dot);
        DirectX::XMMATRIX rotation = DirectX::XMMatrixRotationAxis(DirectX::XMVector3Normalize(cross), angle);
        offset = DirectX::XMVector3Transform(offset, rotation);
    }

    DirectX::XMFLOAT3 centerPos = _centerObject->GetTransform()->GetPosition();
    DirectX::XMFLOAT3 pos{};
    DirectX::XMStoreFloat3(&pos, offset);
    pos.x += centerPos.x;
    pos.y += centerPos.y;
    pos.z += centerPos.z;

    _owner->GetTransform()->SetPosition(pos);
}
