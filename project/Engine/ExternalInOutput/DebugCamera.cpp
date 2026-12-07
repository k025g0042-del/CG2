#include "DebugCamera.h"

void DebugCamera::Initialize() {
	viewMatrix_ = Matrix::MakeIdentity4x4();
	orthographicMatrix_ = Matrix::ZeroClear4x4(orthographicMatrix_);
}

void DebugCamera::Update(Input input) {
	if (input.PushKey(DIK_UP)) {

		//カメラ移動ベクトル
		MathStruct::Vector3 move = { 0,0,moveSpeed_ };
		move = Vector::TransformNormal(move, matRot_);

		translation_ += move;
	}

	if (input.PushKey(DIK_DOWN)) {

		//カメラ移動ベクトル
		MathStruct::Vector3 move = { 0,0,-moveSpeed_ };
		move = Vector::TransformNormal(move, matRot_);

		translation_ += move;
	}

	if (input.PushKey(DIK_RIGHT)) {

		//カメラ移動ベクトル
		MathStruct::Vector3 move = { moveSpeed_,0,0 };
		move = Vector::TransformNormal(move, matRot_);

		translation_ += move;
	}

	if (input.PushKey(DIK_LEFT)) {

		//カメラ移動ベクトル
		MathStruct::Vector3 move = { -moveSpeed_,0,0 };
		move = Vector::TransformNormal(move, matRot_);

		translation_ += move;
	}

	if (input.PushKey(DIK_A)) {
		MathStruct::Matrix4x4 matRotDelta = Matrix::MakeIdentity4x4();
		matRotDelta = matRotDelta * Matrix::MakeRotateYMatrix(-rotateSpeed_);
		matRot_ = matRotDelta * matRot_;
	}

	if (input.PushKey(DIK_D)) {
		MathStruct::Matrix4x4 matRotDelta = Matrix::MakeIdentity4x4();
		matRotDelta = matRotDelta * Matrix::MakeRotateYMatrix(rotateSpeed_);
		matRot_ = matRotDelta * matRot_;
	}

	if (input.PushKey(DIK_W)) {
		MathStruct::Matrix4x4 matRotDelta = Matrix::MakeIdentity4x4();
		matRotDelta = matRotDelta * Matrix::MakeRotateXMatrix(rotateSpeed_);
		matRot_ = matRotDelta * matRot_;
	}

	if (input.PushKey(DIK_S)) {
		MathStruct::Matrix4x4 matRotDelta = Matrix::MakeIdentity4x4();
		matRotDelta = matRotDelta * Matrix::MakeRotateXMatrix(-rotateSpeed_);
		matRot_ = matRotDelta * matRot_;
	}

	if (input.PushKey(DIK_Q)) {
		MathStruct::Matrix4x4 matRotDelta = Matrix::MakeIdentity4x4();
		matRotDelta = matRotDelta * Matrix::MakeRotateZMatrix(-rotateSpeed_);
		matRot_ = matRotDelta * matRot_;
	}

	if (input.PushKey(DIK_E)) {
		MathStruct::Matrix4x4 matRotDelta = Matrix::MakeIdentity4x4();
		matRotDelta = matRotDelta * Matrix::MakeRotateZMatrix(rotateSpeed_);
		matRot_ = matRotDelta * matRot_;
	}

	viewMatrix_ = Matrix::Multiply(Matrix::MakeScaleMatrix({ 1.0f,1.0f,1.0f }), Matrix::Multiply(matRot_, Matrix::MakeTranslateMatrix(translation_)));
	viewMatrix_ = Matrix::Inverse(viewMatrix_);
}
