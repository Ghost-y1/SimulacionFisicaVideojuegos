#include "BuoyancyGenerator.h"
#include "Particle.h"

BuoyancyGenerator::BuoyancyGenerator(float waterHeight, float objectHeight, float volume, float liquidDensity)
    : m_waterHeight(waterHeight), m_objectHeight(objectHeight), m_volume(volume), m_liquidDensity(liquidDensity)
{
}

Vector3D BuoyancyGenerator::calculateForce(const Particle& particle, float dt)
{
    float h = particle.getPosition().y;
    float immersed;

    if (h - m_waterHeight > m_objectHeight * 0.5f)
        immersed = 0.0f;
    else if (m_waterHeight - h > m_objectHeight * 0.5f)
        immersed = 1.0f;
    else
        immersed = (m_waterHeight - h) / m_objectHeight + 0.5f;

    float forceY = m_liquidDensity * m_volume * immersed * 9.8f;

    return Vector3D(0.0f, forceY, 0.0f);
}

void BuoyancyGenerator::setVolume(float volume)
{
    m_volume = volume;
}

void BuoyancyGenerator::setLiquidDensity(float density) {
    m_liquidDensity = density;

}