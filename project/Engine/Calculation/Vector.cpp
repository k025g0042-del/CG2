#include "Vector.h"
#include "cmath"
#include "Matrix.h"

MathStruct::Vector3 Vector::Add(const MathStruct::Vector3& vector1, const MathStruct::Vector3& vector2) {
	MathStruct::Vector3 result;

	result.x = vector1.x + vector2.x;
	result.y = vector1.y + vector2.y;
	result.z = vector1.z + vector2.z;

	return result;
}

MathStruct::Vector3 Vector::Subtract(const MathStruct::Vector3& vector1, const MathStruct::Vector3& vector2) {
	MathStruct::Vector3 result;

	result.x = vector1.x - vector2.x;
	result.y = vector1.y - vector2.y;
	result.z = vector1.z - vector2.z;

	return result;
}

MathStruct::Vector3 Vector::Multiply(float scalar, const MathStruct::Vector3& vector) {
	MathStruct::Vector3 result;

	result.x = scalar * vector.x;
	result.y = scalar * vector.y;
	result.z = scalar * vector.z;

	return result;
}

float Vector::Dot(const MathStruct::Vector3& vector1, const MathStruct::Vector3& vector2) {
	float result;

	result = vector1.x * vector2.x + vector1.y * vector2.y + vector1.z * vector2.z;

	return result;
}

float Vector::Length(const MathStruct::Vector3& vector) {
	float result;

	result = sqrtf(Dot(vector, vector));

	return result;
}

MathStruct::Vector3 Vector::Normalize(const MathStruct::Vector3& vector) {
	MathStruct::Vector3 result = { 0 };

	float length = Length(vector);

	if (length == 0) {
		return result;
	}

	result.x = vector.x / length;
	result.y = vector.y / length;
	result.z = vector.z / length;

	return result;
}


MathStruct::Vector3 Vector::Cross(const MathStruct::Vector3& v1, const MathStruct::Vector3& v2) {
	MathStruct::Vector3 result;
	
	result.x = v1.y * v2.z - v1.z * v2.y;
	result.y = v1.z * v2.x - v1.x * v2.z;
	result.z = v1.x * v2.y - v1.y * v2.x;

	return result;
}

MathStruct::Vector3 Vector::TransformNormal(const MathStruct::Vector3& v, const MathStruct::Matrix4x4& m) {
	MathStruct::Vector3 result = {
		v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0],
		v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1],
		v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2]
	};

	return result;
}
