#include "AnchoredSpringGenerator.h"
#include "Particle.h"

AnchoredSpringGenerator::AnchoredSpringGenerator(Vector3D anchor, float k, float restLength)
    : m_anchor(anchor), m_k(k), m_restLength(restLength)
{
}

Vector3D AnchoredSpringGenerator::calculateForce(const Particle& particle, float dt)
{
    Vector3D direction = particle.getPosition() - m_anchor;
    float length = direction.magnitude();

    if (length < 0.001f)
        return Vector3D();

    float extension = length - m_restLength;

    return direction.normalize() * (-m_k * extension);
}

void AnchoredSpringGenerator::increaseK(float value)
{
    m_k += value;
}

void AnchoredSpringGenerator::decreaseK(float value)
{
    m_k -= value;

    if (m_k < 0.0f)
        m_k = 0.0f;
}

float AnchoredSpringGenerator::getK() const
{
    return m_k;
}