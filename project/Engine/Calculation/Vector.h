#pragma once
#include "MathStruct.h"

struct Matrix4x4;


class Vector {
private:
	static const int kColumnWidth = 60;
public:
	/// <summary>
	/// 加算
	/// </summary>
	/// <param name="vector1"></param>
	/// <param name="vector2"></param>
	/// <returns></returns>
	static MathStruct::Vector3 Add(const MathStruct::Vector3& vector1, const MathStruct::Vector3& vector2);
	
	/// <summary>
	/// 減算
	/// </summary>
	/// <param name="vector1"></param>
	/// <param name="vector2"></param>
	/// <returns></returns>
	static MathStruct::Vector3 Subtract(const MathStruct::Vector3& vector1, const MathStruct::Vector3& vector2);

	/// <summary>
	/// スカラー倍
	/// </summary>
	/// <param name="scalar"></param>
	/// <param name="vector"></param>
	/// <returns></returns>
	static MathStruct::Vector3 Multiply(float scalar, const MathStruct::Vector3& vector);

	/// <summary>
	/// 内積
	/// </summary>
	/// <param name="vector1"></param>
	/// <param name="vector2"></param>
	/// <returns></returns>
	static float Dot(const MathStruct::Vector3& vector1, const MathStruct::Vector3& vector2);

	/// <summary>
	/// 長さ(ノルム)
	/// </summary>
	/// <param name="vector"></param>
	/// <returns></returns>
	static float Length(const MathStruct::Vector3& vector);

	/// <summary>
	/// 正規化
	/// </summary>
	/// <param name="vector"></param>
	/// <returns></returns>
	static MathStruct::Vector3 Normalize(const MathStruct::Vector3& vector);

	/// <summary>
	/// クロス積
	/// </summary>
	/// <param name="v1"></param>
	/// <param name="v2"></param>
	/// <returns></returns>
	static MathStruct::Vector3 Cross(const MathStruct::Vector3& v1, const MathStruct::Vector3& v2);

	/// <summary>
	/// ベクトル変換
	/// </summary>
	/// <param name="v"></param>
	/// <param name="m"></param>
	/// <returns></returns>
	static MathStruct::Vector3 TransformNormal(const MathStruct::Vector3& v, const MathStruct::Matrix4x4& m);
};

