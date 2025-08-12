#pragma once

#include "Component.h"

class GameObject;

class Follower : public Component
{
public:
	Follower(GameObject* owner, GameObject* target);
	~Follower(void) = default;

public:
	virtual void Initialize(void) override {};
	virtual void Update(void) override;
	virtual void Render(void) override {};

private:
	GameObject* _target;
};