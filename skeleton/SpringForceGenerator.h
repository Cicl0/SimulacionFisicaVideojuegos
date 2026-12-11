#pragma once

#include "Particle.h"
#include "ForceGenerator.h"

class SpringForceGenerator : public ForceGenerator
{
public:
	SpringForceGenerator(float sc, float rl, Particle* other, double b = 0.0) :
		k(sc),
		restLength(rl),
		otherParticle(other),
		b(b)
	{ }
	~SpringForceGenerator() {}

	virtual void updateForce(const std::vector<Particle*>& particles, double dt) override;

	void setK(double newK) { k = newK; }
	double getK() const { return k; }
	void setB(double newB) { b = newB; }
	double getB() const { return b; }

	// bc = 2 * sqrt(k * m)
	double getCriticalDamping(double mass) const { return 2.0 * std::sqrt(k * mass); }

	// ratio < 1: subamortiguado | ratio = 1: crítico | ratio > 1: sobreamortiguado
	void setDampingRatio(double ratio, double mass) { b = ratio * getCriticalDamping(mass); }


	const char* name() const override { return "Muelle"; }

	void drawUI() override {
		ImGui::Checkbox("Activo", &active);
		ImGui::DragScalar("k", ImGuiDataType_Double, &k, 0.01f);
		ImGui::DragScalar("restLength", ImGuiDataType_Double, &restLength, 0.01f);
	}
private:
	double k;
	double restLength;
	double b = 0.0;
	Particle* otherParticle;

	bool active;
};

