#include "Light.h"

#include "..\02_Scene\GameObject.h"

Light::Light(GameObject* owner)
	: _direction(0.f, -1.f, 0.f)
	, _color(1.f, 1.f, 1.f)
	, _ambientColor(1.f, 1.f, 1.f)
	, _diffuseColor(1.f, 1.f, 1.f)
	, _specularColor(1.f, 1.f, 1.f)
	, _emissiveColor(0.f, 0.f, 0.f)
	, _intensity(1.f)
	, _ambientIntensity(0.1f)
	, _diffuseIntensity(1.f)
	, _specularIntensity(1.f)
	, _emissiveIntensity(0.f)
{
	_owner = owner;
}
