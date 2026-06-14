#pragma once

#include "AqueCore/Core.h"
#include "AqueCore/Layer.h"

#include <memory>
#include <vector>

namespace AQC {
	class AQC_API LayerStack {
	public:
		LayerStack();
		~LayerStack();

		LayerStack(const LayerStack&) = delete;
		LayerStack& operator=(const LayerStack&) = delete;

		void PushLayer(Layer* layer);
		void PushOverlay(Layer* layer);
		void PopLayer(Layer* layer);
		void PopOverlay(Layer* layer);

		std::vector<std::unique_ptr<Layer>>::iterator begin() { return m_Layers.begin(); }
		std::vector<std::unique_ptr<Layer>>::iterator end() { return m_Layers.end(); }

	private:
		std::vector<std::unique_ptr<Layer>> m_Layers;
		unsigned int m_LayerInsertIndex = 0;
	};
}
