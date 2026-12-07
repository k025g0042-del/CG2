#pragma once
#include"Engine/Base/DirectXBasics.h"
class SpriteShare {
public: //メンバ関数

	/// <summary>
	/// 初期化
	/// </summary>
	void Initialize(DirectXBasics* directXBasics);

	/// <summary>
	/// 共通描画設定
	/// </summary>
	void ShareDrawSetting();

	DirectXBasics* GetDirectXBasics()const { return directXBasics_; }
private: //プライベート関数
	/// <summary>
	/// ルートシグネチャの作成
	/// </summary>
	void RootSignatureCreate();

	void GraphicsPipelineStateGenerate();

private: // メンバ変数
	DirectXBasics* directXBasics_;

	Microsoft::WRL::ComPtr<ID3D12RootSignature> rootSignature_;

	Microsoft::WRL::ComPtr<ID3D12PipelineState> graphicsPipelineState_;

};

