/// <file>Module.cpp</file>
/// <summary>
/// モジュールクラスの実装。
/// </summary>
/// <remarks>
/// Copyright (c) 2026 junya005
///
/// https://github.com/junya005/yamaneko-engine
/// </remarks>


#include "yamaneko/director/scene/Module.h"
#include "yamaneko/director/scene/GameObject.h"

namespace yamaneko_engine::director {
	void Module::Initialize() {
		OnInitialize();
	}

	void Module::Update(float delta_time) {
		if (!is_active_) return;
		OnUpdate(delta_time);
		for (auto& child : children_) {
			if (child) {
				child->Update(delta_time);
			}
		}
	}

	void Module::Render() {
		if (!is_active_) return;
		OnRender();
		for (auto& child : children_) {
			if (child) {
				child->Render();
			}
		}
	}

	GameObject* Module::GetGameObject() const { return owner_; }
	yamaneko_engine::Transform& Module::GetTransform() const { return owner_->transform; }
	RHIShader* Module::GetShader() const { return owner_->shader; }

}