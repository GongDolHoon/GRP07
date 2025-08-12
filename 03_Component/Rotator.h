#pragma once

#include "Component.h"
#include <DirectXMath.h>

class TimeManager;

class Rotator : public Component
{
public:
	Rotator(GameObject* owner, TimeManager* timeManager, const DirectX::XMFLOAT3& speed, float* timeScale);
	~Rotator(void) = default;

public:
	virtual void Initialize(void) override {}
	virtual void Update(void) override;
	virtual void Render(void) override {}

private:
	TimeManager* _timeManager;
	DirectX::XMFLOAT3 _speed;
	float* _timeScale;
};