#pragma once

#include "Component.h"

#include <DirectXMath.h>

class RenderManager;
class InputManager;
class TimeManager;

class Camera : public Component
{
public:
	Camera(GameObject* owner, RenderManager* renderManager, InputManager* inputManager, TimeManager* timeManager);
	virtual ~Camera(void) = default;

public:
	virtual void Initialize(void) override {}
	virtual void Update(void) override;
	virtual void Render(void) override {}

public:
	void MoveTo(const DirectX::XMFLOAT3& position, const DirectX::XMFLOAT3& rotation, float time = 1.0f);
	void Follow(GameObject* target, float duration);

public:
	inline void SetProjection(const DirectX::XMMATRIX& projection) { _projection = projection; }
	inline void SetMoveSpeed(float speed) { _speed = speed; }
	inline void SetRotationSpeed(float speed) { _rotationSpeed = speed; }

private:
	RenderManager* _renderManager;
	InputManager* _inputManager;
	TimeManager* _timeManager;
	DirectX::XMMATRIX _projection;
	float _speed;
	float _rotationSpeed;
	DirectX::XMFLOAT3 _startPosition;
	DirectX::XMFLOAT3 _targetPosition;
	DirectX::XMFLOAT3 _startRotation;
	DirectX::XMFLOAT3 _targetRotation;
	float _moveDuration;
	float _moveElapsed;
	bool _isMoving;
	GameObject* _followTarget;
	float _followDuration;
	float _followElapsed;
	bool _isFollowing;
};