#pragma once

#include "Scene.h"
#include "RenderUtils.hpp"

#include "Bullet.h"

#include "ParticleSystem.h"
#include "Generator.h"

#include "ForceRegistry.h"
#include "SpringForceGenerator.h"
#include "GravityForceGenerator.h"

#include <imgui.h>

class P1S_Scene : public Scene
{
public:
	explicit P1S_Scene(std::string name) : Scene(std::move(name)) {}

	void init() override;

	void update(double dt) override;

	void cleanup() override;

	void keyPress(unsigned char key, const physx::PxTransform& cameraTransform) override;

	void drawUI();

private:
	physx::PxTransform m_transform;
	RenderItem* m_renderItem{ nullptr };

	Generator* generator;

	std::vector<ParticleSystem*> particleSystems;

	ForceRegistry* forceRegistry;

	std::vector<ForceGenerator*> fgList;

	ParticleSystem* particleSys = nullptr;
};



