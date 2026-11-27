#include "SpringGenerator.h"
#include "Particle.h"

SpringGenerator::SpringGenerator(Particle* p1, Particle* p2, float k, float restLength)
    : m_p1(p1), m_p2(p2), m_k(k), m_restLength(restLength)
{
}

Vector3D SpringGenerator::calculateForce(const Particle& particle, float dt)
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

    if (length < 0.001f)
        return Vector3D();

    float extension = length - m_restLength;

    return direction.normalize() * (-m_k * extension);
}

void SpringGenerator::setK(float k)
{
    m_k = k;
}

float SpringGenerator::getK() const
{
    return m_k;
}