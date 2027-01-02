#include "ScenePanel.h"

#include <iterator>
#include <imgui.h>

#include "Scene/SceneLibrary.h"

bool DrawScenePanel(int& sceneIndex)
{
	bool changed = false;
	ImGui::SeparatorText("Scene");
	if(ImGui::BeginCombo("Scene", SCENES[sceneIndex].name))
	{
		for(int i = 0; i < std::size(SCENES); ++i)
		{
			const bool isSelected = (sceneIndex == i);
			if(ImGui::Selectable(SCENES[i].name, isSelected) && !isSelected)
			{
				sceneIndex = i;
				changed = true;
			}
			if(isSelected)
				ImGui::SetItemDefaultFocus();
		}
		ImGui::EndCombo();
	}

	return changed;
}