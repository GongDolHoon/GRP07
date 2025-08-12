#pragma once

#include "Mesh.h"

class CircleLineMesh : public Mesh
{
public:
	CircleLineMesh(void) = default;
	~CircleLineMesh(void) = default;

public:
	bool Initialize(ID3D11Device* device, float radius, uint32_t segments, bool dotted = false);
};