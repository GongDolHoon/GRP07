#pragma once

#include <memory>
#include <vector>
#include <typeindex>
#include <unordered_map>

#include "..\03_Component\Transform.h"

class Component;

class GameObject
{
public:
	GameObject(void);
	~GameObject(void) = default;

public:
	void Initialize(void);
	void Update(void);
	void Render(void);

public:
    template<typename COMPONENT, typename... Args>
    COMPONENT* AddComponent(Args&&... args)
    {
        auto component = std::make_unique<COMPONENT>(this, std::forward<Args>(args)...);
        COMPONENT* ptr = component.get();
        _components.emplace_back(std::move(component));
        _componentMap[typeid(COMPONENT)] = ptr;
        return ptr;
    }

    template<typename COMPONENT>
    COMPONENT* GetComponent(void) const
    {
        auto it = _componentMap.find(typeid(COMPONENT));
        if (it != _componentMap.end())
        {
            return dynamic_cast<COMPONENT*>(it->second);
        }
        return nullptr;
    }

public:
	inline Transform* GetTransform(void) const { return _transform.get(); }

private:
    std::unique_ptr<Transform> _transform;
    std::vector<std::unique_ptr<Component>> _components;
    std::unordered_map<std::type_index, Component*> _componentMap;
};