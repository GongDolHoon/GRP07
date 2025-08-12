#include "Camera.h"

#include <cmath>

#include "..\01_Manager\RenderManager.h"
#include "..\01_Manager\InputManager.h"
#include "..\01_Manager\TimeManager.h"
#include "..\02_Scene\GameObject.h"

Camera::Camera(GameObject* owner, RenderManager* renderManager, InputManager* inputManager, TimeManager* timeManager)
	: _renderManager(renderManager)
	, _inputManager(inputManager)
	, _timeManager(timeManager)
	, _projection(DirectX::XMMatrixIdentity())
	, _speed(8.f)
	, _rotationSpeed(0.3f)
	, _startPosition(0.f, 0.f, 0.f)
	, _targetPosition(0.f, 0.f, 0.f)
	, _startRotation(0.f, 0.f, 0.f)
	, _targetRotation(0.f, 0.f, 0.f)
	, _moveDuration(1.f)
	, _moveElapsed(0.f)
	, _isMoving(false)
	, _followTarget(nullptr)
	, _followDuration(0.f)
	, _followElapsed(0.f)
	, _isFollowing(false)
{
	_owner = owner;
}

void Camera::Update(void)
{
	if (_owner == nullptr || _renderManager == nullptr || _timeManager == nullptr)
	{
		return;
	}

	float dt = _timeManager->GetDeltaTime();

	if (_isMoving)
	{
		_moveElapsed += dt;
		float t = _moveElapsed / _moveDuration;
		if (t >= 1.f)
		{
			t = 1.f;
			_isMoving = false;
		}

		DirectX::XMVECTOR posStart = DirectX::XMLoadFloat3(&_startPosition);
		DirectX::XMVECTOR posTarget = DirectX::XMLoadFloat3(&_targetPosition);
		DirectX::XMVECTOR posVec = DirectX::XMVectorLerp(posStart, posTarget, t);
		DirectX::XMFLOAT3 pos;
		DirectX::XMStoreFloat3(&pos, posVec);
		_owner->GetTransform()->SetPosition(pos);
		DirectX::XMVECTOR rotStart = DirectX::XMLoadFloat3(&_startRotation);
		DirectX::XMVECTOR rotTarget = DirectX::XMLoadFloat3(&_targetRotation);
		DirectX::XMVECTOR rotVec = DirectX::XMVectorLerp(rotStart, rotTarget, t);
		DirectX::XMFLOAT3 rot;
		DirectX::XMStoreFloat3(&rot, rotVec);
		_owner->GetTransform()->SetRotation(rot);

	}
	else if (_inputManager != nullptr)
	{
		DirectX::XMFLOAT3 pos = _owner->GetTransform()->GetPosition();
		DirectX::XMFLOAT3 rot = _owner->GetTransform()->GetRotation();
		DirectX::XMMATRIX rotMat = DirectX::XMMatrixRotationRollPitchYaw(rot.x, rot.y, rot.z);
		DirectX::XMVECTOR forward = DirectX::XMVector3TransformNormal(DirectX::XMVectorSet(0.f, 0.f, 1.f, 0.f), rotMat);
		DirectX::XMVECTOR right = DirectX::XMVector3TransformNormal(DirectX::XMVectorSet(1.f, 0.f, 0.f, 0.f), rotMat);
		DirectX::XMVECTOR movement = DirectX::XMVectorZero();

		if (_inputManager->IsKeyPressed(KeyType::W))
		{
			movement = DirectX::XMVectorAdd(movement, DirectX::XMVectorScale(forward, _speed * dt));
		}
		if (_inputManager->IsKeyPressed(KeyType::S))
		{
			movement = DirectX::XMVectorAdd(movement, DirectX::XMVectorScale(forward, -_speed * dt));
		}
		if (_inputManager->IsKeyPressed(KeyType::A))
		{
			movement = DirectX::XMVectorAdd(movement, DirectX::XMVectorScale(right, -_speed * dt));
		}
		if (_inputManager->IsKeyPressed(KeyType::D))
		{
			movement = DirectX::XMVectorAdd(movement, DirectX::XMVectorScale(right, _speed * dt));
		}
		DirectX::XMVECTOR posVec = DirectX::XMLoadFloat3(&pos);
		posVec = DirectX::XMVectorAdd(posVec, movement);
		DirectX::XMStoreFloat3(&pos, posVec);
		_owner->GetTransform()->SetPosition(pos);

		if (_inputManager->IsKeyPressed(KeyType::RightMouse))
		{
			DirectX::XMFLOAT3 rot = _owner->GetTransform()->GetRotation();
			rot.y += _inputManager->GetMouseDeltaX() * _rotationSpeed * dt;
			rot.x += _inputManager->GetMouseDeltaY() * _rotationSpeed * dt;
			_owner->GetTransform()->SetRotation(rot);
		}
	}

	if (_isFollowing && _followTarget != nullptr)
	{
		DirectX::XMFLOAT3 camPos = _owner->GetTransform()->GetPosition();
		DirectX::XMFLOAT3 targetPos = _followTarget->GetTransform()->GetPosition();
		DirectX::XMFLOAT3 dir = { targetPos.x - camPos.x, targetPos.y - camPos.y, targetPos.z - camPos.z };
		float distance = std::sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
		float yaw = std::atan2(dir.x, dir.z);
		float pitch = -std::asin(dir.y / distance);
		_owner->GetTransform()->SetRotation({ pitch, yaw, 0.f });

		_followElapsed += dt;
		if (_followElapsed >= _followDuration)
		{
			_isFollowing = false;
		}
	}

	DirectX::XMMATRIX world = _owner->GetTransform()->GetWorldMatrix();
	DirectX::XMMATRIX view = DirectX::XMMatrixInverse(nullptr, world);
	_renderManager->SetCameraPosition(_owner->GetTransform()->GetPosition());
	_renderManager->SetViewProjection(view, _projection);
}

void Camera::MoveTo(const DirectX::XMFLOAT3& position, const DirectX::XMFLOAT3& rotation, float time)
{
	_startPosition = _owner->GetTransform()->GetPosition();
	_startRotation = _owner->GetTransform()->GetRotation();
	_targetPosition = position;
	_targetRotation = rotation;
	_moveDuration = time;
	_moveElapsed = 0.f;
	_isMoving = true;
}

void Camera::Follow(GameObject* target, float duration)
{
	_followTarget = target;
	_followDuration = duration;
	_followElapsed = 0.f;
	_isFollowing = target != nullptr;
}
