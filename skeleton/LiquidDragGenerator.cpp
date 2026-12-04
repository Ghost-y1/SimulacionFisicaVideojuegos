#include "LiquidDragGenerator.h"
#include "Particle.h"

LiquidDragGenerator::LiquidDragGenerator(float waterHeight, float objectHeight, float k1)
    : WindGenerator(Vector3D(), k1, 0.0f),
    m_waterHeight(waterHeight), m_objectHeight(objectHeight)
{
}

Vector3D LiquidDragGenerator::calculateForce(const Particle& particle, float dt)
{
    // Proporcion del objeto sumergido
    float immersed = (m_waterHeight - particle.getPosition().y) / m_objectHeight + 0.5f;

    if (immersed <= 0.0f)
        return Vector3D();

    if (immersed > 1.0f)
        immersed = 1.0f;

    // Rozamiento del liquido
    return WindGenerator::calculateForce(particle, dt) * immersed;
}

void LiquidDragGenerator::setViscosity(float k1)
{
    m_k1 = k1;
}