#include "Sprite.h"
#include "SpriteShare.h"
#include "Engine/Calculation/Matrix.h"

void Sprite::Initialize(SpriteShare* spriteShare) {
	spriteShare_ = spriteShare;

	VertexDataCreate();
	MaterialDataCreate();
	TransformationMatrixData();

	textureSrvHandleGPU_[0] = spriteShare_->GetDirectXBasics()->GetSRVGPUDescriptorHandle(1);

}

void Sprite::Update() {
	//頂点リソースにデータを書き込む(四点分)
	//左下
	vertexData_[0].position = { 0.0f,360.0f,0.0f,1.0f };
	vertexData_[0].texcoord = { 0.0f,1.0f };
	vertexData_[0].normal = { 0.0f,0.0f,-1.0f };
	//左上
	vertexData_[1].position = { 0.0f,0.0f,0.0f,1.0f };
	vertexData_[1].texcoord = { 0.0f,0.0f };
	vertexData_[1].normal = { 0.0f,0.0f,-1.0f };
	//右下
	vertexData_[2].position = { 640.0f,360.0f,0.0f,1.0f };
	vertexData_[2].texcoord = { 1.0f,1.0f };
	vertexData_[2].normal = { 0.0f,0.0f,-1.0f };
	//右上
	vertexData_[3].position = { 640.0f,0.0f,0.0f,1.0f };
	vertexData_[3].texcoord = { 1.0f,0.0f };
	vertexData_[3].normal = { 0.0f,0.0f,-1.0f };

	//インデックスリソースにデータを書き込む(六個分)
	indexData_[0] = 0;
	indexData_[1] = 1;
	indexData_[2] = 2;
	indexData_[3] = 1;
	indexData_[4] = 3;
	indexData_[5] = 2;

	MathStruct::Transform transform = { { 1.0f,1.0f,1.0f },{ 0.0f,0.0f,0.0f },{ 0.0f,0.0f,0.0f } };

	//Sprute用のWorldViewProjectionMatrixを作る
	MathStruct::Matrix4x4 worldMatrix = Matrix::MakeAffineMatrix(transform.scale, transform.rotate, transform.translate);
	MathStruct::Matrix4x4 viewMatrix = Matrix::MakeIdentity4x4();
	MathStruct::Matrix4x4 projectionMatrix = Matrix::MakeOrthographicMatrix(0.0f, 0.0f, float(WinAPI::kClientWidth), float(WinAPI::kClientHeight), 0.0f, 100.0f);
	MathStruct::Matrix4x4 worldViewProjectionMatrix = Matrix::Multiply(worldMatrix, Matrix::Multiply(viewMatrix, projectionMatrix));
	transformationMatrixData_->WVP = worldViewProjectionMatrix;
	transformationMatrixData_->World = worldMatrix;

	//UVTransform用の行列作成
	MathStruct::Matrix4x4 uvTransformMatrix = Matrix::MakeScaleMatrix(uvTransform_.scale);
	uvTransformMatrix = Matrix::Multiply(uvTransformMatrix, Matrix::MakeRotateZMatrix(uvTransform_.rotate.z));
	uvTransformMatrix = Matrix::Multiply(uvTransformMatrix, Matrix::MakeTranslateMatrix(uvTransform_.translate));
	materialData_->uvTransform = uvTransformMatrix;

}

void Sprite::Draw() {
	//VBVを設定する
	spriteShare_->GetDirectXBasics()->GetCommandList()->IASetVertexBuffers(0, 1, &vertexBufferView_);
	//IBAを設定
	spriteShare_->GetDirectXBasics()->GetCommandList()->IASetIndexBuffer(&indexBufferView_);

	//マテリアルCBufferの場所を設定
	spriteShare_->GetDirectXBasics()->GetCommandList()->SetGraphicsRootConstantBufferView(0, materialResource_->GetGPUVirtualAddress());
	//TransformationMatrixCBufferの場所を設定
	spriteShare_->GetDirectXBasics()->GetCommandList()->SetGraphicsRootConstantBufferView(1, transformationMatrixResource_->GetGPUVirtualAddress());

	//Sprite用の画像
	spriteShare_->GetDirectXBasics()->GetCommandList()->SetGraphicsRootDescriptorTable(2, textureSrvHandleGPU_[0]);

	//描画!(DrawCall/ドローコール)
	spriteShare_->GetDirectXBasics()->GetCommandList()->DrawIndexedInstanced(6, 1, 0, 0, 0);

}

void Sprite::VertexDataCreate() {
	//リソースの作成
	vertexResource_ = spriteShare_->GetDirectXBasics()->CreateBufferResource(sizeof(VertexData) * 4);
	indexResource_ = spriteShare_->GetDirectXBasics()->CreateBufferResource(sizeof(uint32_t) * 6);

	//バッファービューの作成(値の設定のみ)
	//リソースの先頭のアドレスから使う
	vertexBufferView_.BufferLocation = vertexResource_->GetGPUVirtualAddress();

	//使用するリソースのサイズは頂点6つ分のサイズ
	vertexBufferView_.SizeInBytes = sizeof(VertexData) * 4;

	//1頂点当たりのサイズ
	vertexBufferView_.StrideInBytes = sizeof(VertexData);

	//リソースの先頭のアドレスから使う
	indexBufferView_.BufferLocation = indexResource_->GetGPUVirtualAddress();

	//使用するリソースのサイズはインデックス6つ分のサイズ
	indexBufferView_.SizeInBytes = sizeof(uint32_t) * 6;

	//インデックスはuint32_tとする
	indexBufferView_.Format = DXGI_FORMAT_R32_UINT;

	//バーティクスリソースにデータを書き込む
	vertexResource_->Map(0, nullptr, reinterpret_cast<void**>(&vertexData_));

	

	//インデックスリソースにデータを書き込む
	indexResource_->Map(0, nullptr, reinterpret_cast<void**>(&indexData_));

}

void Sprite::MaterialDataCreate() {
	//マテリアル用のリソースを作る。今回はcolor１つ分のサイズを用意する
	materialResource_ = spriteShare_->GetDirectXBasics()->CreateBufferResource(sizeof(Material));

	//書き込むためのアドレスを取得
	materialResource_->Map(0, nullptr, reinterpret_cast<void**>(&materialData_));

	//色を書き込む
	materialData_->color = MathStruct::Vector4(1.0f, 1.0f, 1.0f, 1.0f);
	materialData_->enableLighting = false;
	materialData_->uvTransform = Matrix::MakeIdentity4x4();

}

void Sprite::TransformationMatrixData() {
	//座標変換行列リソースを作る
	transformationMatrixResource_ = spriteShare_->GetDirectXBasics()->CreateBufferResource(sizeof(TransformationMatrix));

	//書き込むためのアドレスを取得
	transformationMatrixResource_->Map(0, nullptr, reinterpret_cast<void**>(&transformationMatrixData_));

	//単位行列を書き込んで置く
	transformationMatrixData_->WVP = Matrix::MakeIdentity4x4();
	transformationMatrixData_->World = Matrix::MakeIdentity4x4();

}
