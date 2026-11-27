#pragma once

#include "ForceGenerator.h"

class TemporaryForceGenerator : public ForceGenerator
{
public:
    TemporaryForceGenerator(Vector3D force);

    Vector3D calculateForce(const Particle& particle, float dt) override;
    void update(float dt) override;

    void activate(float duration);

private:
    Vector3D m_force;
    float m_timeLeft;
};