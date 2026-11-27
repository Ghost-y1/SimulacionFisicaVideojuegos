#include "TemporaryForceGenerator.h"

TemporaryForceGenerator::TemporaryForceGenerator(Vector3D force)
    : m_force(force), m_timeLeft(0.0f)
{
}

Vector3D TemporaryForceGenerator::calculateForce(const Particle& particle, float dt)
{
    if (m_timeLeft <= 0.0f)
        return Vector3D();

    return m_force;
}

void TemporaryForceGenerator::update(float dt)
{
    if (m_timeLeft > 0.0f)
        m_timeLeft -= dt;
}

void TemporaryForceGenerator::activate(float duration)
{
    m_timeLeft = duration;
}