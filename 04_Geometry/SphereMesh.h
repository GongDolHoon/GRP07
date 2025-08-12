#pragma once

#include "Mesh.h"

class SphereMesh : public Mesh
{
public:
	SphereMesh(void) = default;
	~SphereMesh(void) = default;

public:
	bool Initialize(ID3D11Device* device);
};