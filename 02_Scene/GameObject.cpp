#include "GameObject.h"

#include <algorithm>

#include "..\03_Component\Component.h"
#include "..\03_Component\Transform.h"

GameObject::GameObject(void)
{
	_transform = std::make_unique<Transform>(this);
}

void GameObject::Initialize(void)
{
	_transform->Initialize();

	for (const auto& component : _components)
	{
		component->Initialize();
	}
}

void GameObject::Update(void)
{
	_transform->Update();

	for (const auto& component : _components)
	{
		component->Update();
	}
}

void GameObject::Render(void)
{
	for (const auto& component : _components)
	{
		component->Render();
	}
}
