#pragma once
#include<Windows.h>
#include "Engine/Calculation/MathStruct.h"
#include <cstdint>
#include <d3d12.h>
#include<wrl.h>


class SpriteShare;

class Sprite {
public: //メンバ関数

	/// <summary>
	/// 初期化
	/// </summary>
	/// <param name="spriteShare_"></param>
	void Initialize(SpriteShare* spriteShare_);

	/// <summary>
	/// 更新
	/// </summary>
	void Update();

	/// <summary>
	/// 描画
	/// </summary>
	void Draw();

private: //メンバ変数
	struct VertexData {
		MathStruct::Vector4 position;
		MathStruct::Vector2 texcoord;
		MathStruct::Vector3 normal;
	};

	struct Material {
		MathStruct::Vector4 color;
		int32_t enableLighting;
		float padding[3];
		MathStruct::Matrix4x4 uvTransform;
	};

	struct TransformationMatrix {
		MathStruct::Matrix4x4 WVP;
		MathStruct::Matrix4x4 World;
	};

	//共通部のポインタ
	SpriteShare* spriteShare_;

	//バッファリソース
	Microsoft::WRL::ComPtr<ID3D12Resource> vertexResource_;
	Microsoft::WRL::ComPtr<ID3D12Resource> indexResource_;

	//バッファリソース内のデータを指すポインタ
	VertexData* vertexData_ = nullptr;
	uint32_t* indexData_ = nullptr;

	//バッファリソースの使い道を補足するバッファビュー
	D3D12_VERTEX_BUFFER_VIEW vertexBufferView_;
	D3D12_INDEX_BUFFER_VIEW indexBufferView_;

	//マテリアル用のリソースを作る。今回はcolor１つ分のサイズを用意する
	Microsoft::WRL::ComPtr<ID3D12Resource> materialResource_;
	//マテリアルにデータを書き込む
	Material* materialData_ = nullptr;

	//TransformationMatrix用のリソースを作る。Matrix4x4 1つ分のサイズを用意する
	Microsoft::WRL::ComPtr<ID3D12Resource> transformationMatrixResource_;
	//バッファリソース内のデータを指すポインタ
	TransformationMatrix* transformationMatrixData_ = nullptr;

	//UVTransform用
	MathStruct::Transform uvTransform_ = {
		{ 1.0f,1.0f,1.0f },
		{ 0.0f,0.0f,0.0f },
		{ 0.0f,0.0f,0.0f },
	};

	D3D12_GPU_DESCRIPTOR_HANDLE textureSrvHandleGPU_[1];


private: //プライベート関数

	/// <summary>
	/// 頂点データ作成
	/// </summary>
	void VertexDataCreate();

	/// <summary>
	/// マテリアルデータ作成
	/// </summary>
	void MaterialDataCreate();

	/// <summary>
	/// 座標変換行列データ作成
	/// </summary>
	void TransformationMatrixData();
};

