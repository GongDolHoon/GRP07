#pragma once

#include "Component.h"

#include <DirectXMath.h>

class TimeManager;

class Orbiter : public Component
{
public:
	Orbiter(GameObject* owner, TimeManager* timeManager, GameObject* center, float semiMajorAxis, float eccentricity, float speed, float* timeScale, DirectX::XMFLOAT3 axis = { 0.f, 1.f, 0.f }, float initialAngle = 0.f);
	~Orbiter(void) = default;
	
public:
	virtual void Initialize(void) override {}
	virtual void Update(void) override;
	virtual void Render(void) override {}

private:
	TimeManager* _timeManager;
	GameObject* _centerObject;
	DirectX::XMFLOAT3 _axis;
	float _semiMajorAxis;
	float _eccentricity;
	float _speed;
	float* _timeScale;
	float _angle;
};