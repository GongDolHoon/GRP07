#pragma once

#include "Mesh.h"

class CubeMesh : public Mesh
{
public:
	CubeMesh(void) = default;
	~CubeMesh(void) = default;

public:
	bool Initialize(ID3D11Device* device);
};