#pragma once

class GameObject;

class Component abstract
{
public:
	virtual ~Component() = default;

public:
	virtual void Initialize(void) = 0;
	virtual void Update(void) = 0;
	virtual void Render(void) = 0;
	
public:
	inline void SetOwner(GameObject* owner) { _owner = owner; }
	inline GameObject* GetOwner(void) const { return _owner; }

protected:
	GameObject* _owner;
};