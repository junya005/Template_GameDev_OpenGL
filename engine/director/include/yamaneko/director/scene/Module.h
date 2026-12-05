/// <file>Module.h</file>
/// <summary>
/// モジュールクラスの宣言。
/// </summary>
/// <remarks>
/// Copyright (c) 2026 junya005
///
/// https://github.com/junya005/yamaneko-engine
/// </remarks>


#pragma once

#include <vector>
#include <memory>
#include "yamaneko/core/math/Transform.h"

namespace yamaneko_engine::director {
	class GameObject;
    struct Transform;
    class RHIShader;

	class Module {
	public:
		virtual ~Module() = default;
		void Initialize();
		void Update(float delta_time);
		void Render();

		void SetOwner(GameObject* owner) { owner_ = owner; }

		template<typename T, typename... Args>
		T* AddChildModule(Args&&... args) {
			auto child = std::make_unique<T>(std::forward<Args>(args)...);
			T* child_ptr = child.get();
			child_ptr->SetParentModule(this);
			children_.push_back(std::move(child));
			child_ptr->Initialize();
			return child_ptr;
		}

		/// <summary>
		/// サブモジュール一覧から、指定した型のサブモジュールを取得します。
		/// </summary>
		/// <typeparam name="T">取得したいサブモジュールの型です。</typeparam>
		/// <returns>指定した型に一致する最初のサブモジュールへのポインタを返します。見つからない場合は nullptr を返します。</returns>
		template<typename T>
		T* GetChildModule() {
			for (auto& child : children_) {
				if (T* casted_child = dynamic_cast<T*>(child.get())) {
					return casted_child;
				}
			}
			return nullptr;
		}

		GameObject* GetGameObject() const;
		yamaneko_engine::Transform& GetTransform() const;
		RHIShader* GetShader() const;

	protected:
		virtual void OnInitialize() {};
		virtual void OnUpdate(float delta_time) {};
		virtual void OnRender() {};

	private:
		bool is_active_ = true;
		GameObject* owner_ = nullptr;
		std::vector<std::unique_ptr<Module>> children_;
	};
}