#pragma once
#include "Engine/Calculation/MathStruct.h"

class SpriteShare;

class Sprite {
public: //メンバ関数

	/// <summary>
	/// 初期化
	/// </summary>
	void Initialize(SpriteShare* spriteShare_);

private: //メンバ変数
	struct VertexData {
		MathStruct::Vector4 position;
		MathStruct::Vector2 texcoord;
		MathStruct::Vector3 normal;
	};

	//共通部のポインタ
	SpriteShare* spriteShare_;

	//バッファリソース
	Microsoft::WRL::ComPtr<ID3D12Resource> vertexResource_ = spriteShare_->GetDirectXBasics()->CreateBufferResource(sizeof(VertexData) * 4);
	Microsoft::WRL::ComPtr<ID3D12Resource> indexResource_ = spriteShare_->GetDirectXBasics()->CreateBufferResource(sizeof(uint32_t) * 6);

	//バッファリソース内のデータを指すポインタ
	VertexData* vertexData_ = nullptr;
	uint32_t* indexData_ = nullptr;

	//バッファリソースの使い道を補足するバッファビュー
};

