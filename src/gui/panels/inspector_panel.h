#pragma once

#include "../gui_panel.h"

class Scene;
class SceneObject;

class InspectorPanel : public GUIPanel{
public:
	SceneObject* currentObject = nullptr;

	void setSelected(SceneObject* object) {
		currentObject = object;
	}

	void draw(Scene* scene, EditorContext& context) override {
		ImGui::Begin("Inspector", &isOpen, ImGuiWindowFlags_NoMove);
		ImGui::Text("Inspector Panel");
		
		ImVec2 screenSize = ImGui::GetIO().DisplaySize;
		ImGui::SetWindowPos(glm::vec2(0.0f));
		ImGui::SetWindowSize(ImVec2(screenSize.x * .20f, screenSize.y));

		// Draw Sliders to adjust transform properties
		if (context.selectedObjectID != -1) {
			SceneObject* activeObj = scene->getObjectByID(context.selectedObjectID);
			ImGui::Text("Selected Object: %s", activeObj->name.c_str());
			ImGui::DragFloat3("Position", &activeObj->transform.position.x, 0.5f);
			ImGui::DragFloat3("Scale", &activeObj->transform.scale.x, 0.5f);
			ImGui::DragFloat3("Rotation", &activeObj->transform.rotation.x, 0.5f);
			ImGui::Text("Properties:");
			ImGui::ColorEdit3("Color", &activeObj->getMaterial()->getProperties()->color.x);
			ImGui::DragFloat3("Ambient", &activeObj->getMaterial()->getProperties()->ambient.x, 0.1f);
			ImGui::ColorEdit3("Diffuse", &activeObj->getMaterial()->getProperties()->diffuse.x, 0.1f);
			ImGui::DragFloat3("Specular", &activeObj->getMaterial()->getProperties()->specular.x, 0.1f);
			ImGui::DragFloat("Shininess", &activeObj->getMaterial()->getProperties()->shininess, 2.0f);
		}
		else {
			ImGui::Text("No object selected!");
		}
		
		ImGui::End();
	}
};