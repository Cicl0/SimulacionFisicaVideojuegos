#pragma once

#include "Generator.h"

class Generator;
class ParticleSystem
{
public:
	ParticleSystem() {}
	
	void addGenerator(Generator* generator) { generators.push_back(generator); }

	void addParticle(Particle* particle) { individualParticles.push_back(particle); }

	std::vector<Generator*>& getGenerators() { return generators; }
	const std::vector<Generator*>& getGenerators() const { return generators; }

	void integrate(double dt) {
		for (auto& generator : generators) {
			generator->integrate(dt);
		}	
		for(auto& particle : individualParticles) {
			particle->integrate(dt);
		}
	}

	void clear() { generators.clear(); }

	std::vector<Particle*> getAllParticles() const {
		std::vector<Particle*> allParticles;
		for (const auto& generator : generators) {
			const auto& particles = generator->getParticles();
			allParticles.insert(allParticles.end(), particles.begin(), particles.end());
		}
		allParticles.insert(allParticles.end(), individualParticles.begin(), individualParticles.end());
		return allParticles;
	}
private:
	std::vector<Generator*> generators;
	std::vector<Particle*> individualParticles;
};

