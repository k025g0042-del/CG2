#pragma once

namespace MathStruct {
	struct Vector4 {
		float x;
		float y;
		float z;
		float w;
	};

	struct Vector3 {
		float x;
		float y;
		float z;

		Vector3& operator*=(float s) { x *= s; y *= s; z *= s; return  *this; }
		Vector3& operator-=(const Vector3& v) { x -= v.x; y -= v.y; z -= v.z; return *this; }
		Vector3& operator+=(const Vector3& v) { x += v.x; y += v.y; z += v.z; return *this; }
		Vector3& operator/=(float s) { x /= s; y /= s; z /= s; return *this; }
	};

	struct Vector2 {
		float x;
		float y;
	};

	struct Matrix4x4 {
		float m[4][4];
	};

	struct Matrix3x3 {
		float m[3][3];
	};

	struct Transform {
		Vector3 scale;
		Vector3 rotate;
		Vector3 translate;
	};
}

