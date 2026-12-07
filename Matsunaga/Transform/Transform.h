#pragma once
#include "../Vector/Vector.h"

class Transform
{
	Vector3 position;
	Vector3 rotation;
	Vector3 scale;

	Transform* parent = nullptr;
};