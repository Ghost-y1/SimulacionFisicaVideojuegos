#include "BungeeGenerator.h"
#include "Particle.h"

BungeeGenerator::BungeeGenerator(Particle* p1, Particle* p2, float k, float restLength)
    : SpringGenerator(p1, p2, k, restLength)
{
}

Vector3D BungeeGenerator::calculateForce(const Particle& particle, float dt)
{
    Particle* other = nullptr;

    if (&particle == m_p1)
        other = m_p2;
    else if (&particle == m_p2)
        other = m_p1;
    else
        return Vector3D();

    Vector3D direction = particle.getPosition() - other->getPosition();
    float length = direction.magnitude();

    if (length <= m_restLength)
        return Vector3D();

    float extension = length - m_restLength;

    return direction.normalize() * (-m_k * extension);
}