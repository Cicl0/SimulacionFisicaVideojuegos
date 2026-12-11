#include "SpringForceGenerator.h"



void
SpringForceGenerator::updateForce(const std::vector<Particle*>& particles, double dt) {
	if (!active) return;

	for (Particle* p : particles) {
		Vector3 dir = otherParticle->getPosition() - p->getPosition(); // de la partícula al anclaje
		const float length = dir.normalize();
		if (length < 1e-6f) continue; // evita normalizar un vector nulo

		const float x = length - restLength;

		// Fuerza elástica: -k·x (hacia el anclaje si está estirado)
		Vector3 Fspring = dir * (float)k * x;

		// Fuerza de amortiguamiento: -b·v (velocidad relativa al anclaje, que es estático)
		Vector3 Fdamp = -(float)b * p->getVelocity();

		p->addForce(Fspring + Fdamp);
	}
}