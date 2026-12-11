#include "P1S_Scene.h"

#include <PxPhysicsAPI.h>
#include <iostream>

using namespace physx;

void P1S_Scene::init() {
		forceRegistry = new ForceRegistry();

		Particle* particle1 = new Particle(Vector3(0.0f, 0.0f, 0.0f),	// Origen
			Vector3(0.0f, 0.0f, 0.0f),	// Velocidad (módulo 0)
			Vector3(0.0f),				// Aceleración
			10.0f, 0.97f,				// Masa y amortiguamiento
			-1.0f,						// Vida
			Vector4(0.0f, 0.0f, 1.0f, 1.0f));						

		Particle* pivot = new Particle(Vector3(0.0f, 30.0f, 0.0f),	// Origen
			Vector3(0.0f, 0.0f, 0.0f),	// Velocidad (módulo 0)
			Vector3(0.0f),				// Aceleración
			10.0f, 0.97f,				// Masa y amortiguamiento
			-1.0f,						// Vida
			Vector4(1.0f, 0.0f, 0.0f, 1.0f));		

		particleSys = new ParticleSystem();
		particleSys->addParticle(particle1);
	

		SpringForceGenerator* spring = forceRegistry->create<SpringForceGenerator>(500.0f, 20.0f, pivot, 3.0);
		GravityForceGenerator* gravity = forceRegistry->create<GravityForceGenerator>(Vector3(0.0f, -9.81f, 0.0f));

		fgList.push_back(spring);
		fgList.push_back(gravity);

		forceRegistry->bind(spring, particleSys);
		forceRegistry->bind(gravity, particleSys);

		//gravity->triggerGravity();

		Snippets::setUICallback([this]() { drawUI(); });
}

void
P1S_Scene::update(double dt) {
	forceRegistry->updateForce(dt);
	particleSys->integrate(dt);
}

void P1S_Scene::cleanup() {
	Snippets::setUICallback(nullptr);

	if (m_renderItem) {
		m_renderItem->release(); // Deregistra y destruye el item
		m_renderItem = nullptr;
	}
}

void P1S_Scene::keyPress(unsigned char key, const physx::PxTransform& cameraTransform) {

}

void
P1S_Scene::drawUI() {
	const ImGuiViewport* vp = ImGui::GetMainViewport();

	// Anclado al lado derecho; cambia a vp->WorkPos.x para el izquierdo
	float w = vp->WorkSize.x * 0.25f;
	ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x + vp->WorkSize.x - w, vp->WorkPos.y));
	ImGui::SetNextWindowSize(ImVec2(w, vp->WorkSize.y));

	ImGuiWindowFlags flags = ImGuiWindowFlags_NoMove
		| ImGuiWindowFlags_NoResize
		| ImGuiWindowFlags_NoCollapse;

	ImGui::Begin("Debug", nullptr, flags);

	if (ImGui::BeginTabBar("DebugTabs")) {

		if (ImGui::BeginTabItem("Fuerzas")) {
			// Sub-pestañas o secciones plegables por generador
			for (auto* fg : fgList) {
				ImGui::PushID(fg);
				if (ImGui::CollapsingHeader(fg->name(), ImGuiTreeNodeFlags_DefaultOpen))
					fg->drawUI();
				ImGui::PopID();
			}
			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Generadores")) {
			for (size_t j = 0; j < particleSystems.size(); ++j) {
				auto& ps = particleSystems[j];
				auto& generators = ps->getGenerators();

				ImGui::PushID((int)j);   // ID único por sistema de partículas

				std::string sysTitle = "Sistema " + std::to_string(j);
				if (ImGui::CollapsingHeader(sysTitle.c_str(), ImGuiTreeNodeFlags_DefaultOpen)) {

					for (size_t i = 0; i < generators.size(); ++i) {
						Generator* gen = generators[i];

						ImGui::PushID((int)i);   // ID único por generador dentro del sistema

						std::string title = "Generador " + std::to_string(i);
						if (ImGui::TreeNodeEx(title.c_str(), ImGuiTreeNodeFlags_DefaultOpen)) {

							bool spawning = gen->isSpawning();
							if (ImGui::Checkbox("Activo", &spawning))
								gen->triggerSpawn();

							ImGui::Text("Partículas: %d", gen->getMaxParticles());
							ImGui::Text("Partículas vivas: %d", gen->getAliveParticles());

							// Intervalo entre generaciones
							float interval = gen->getInterval();
							if (ImGui::SliderFloat("Intervalo (s)", &interval, 0.001f, 1.0f, "%.3f", ImGuiSliderFlags_Logarithmic))
								gen->setInterval(interval);

							// Vida media de las partículas nuevas
							float life = gen->getLifeMean();
							if (ImGui::SliderFloat("Vida media (s)", &life, 0.1f, 20.0f, "%.2f"))
								gen->setLifeMean(life);

							ImGui::TreePop();
						}

						ImGui::PopID();
					}
				}

				ImGui::PopID();
			}

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Stats")) {
			ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
			ImGui::EndTabItem();
		}

		ImGui::EndTabBar();
	}

	ImGui::End();
}