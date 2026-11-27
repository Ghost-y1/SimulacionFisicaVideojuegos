#pragma once

#include "ForceGenerator.h"

class BuoyancyGenerator : public ForceGenerator
{
public:
    BuoyancyGenerator(float waterHeight, float objectHeight, float volume, float liquidDensity = 1000.0f);

    Vector3D calculateForce(const Particle& particle, float dt) override;

    void setVolume(float volume);
    void setLiquidDensity(float volume);
private:
    float m_waterHeight;
    float m_objectHeight;
    float m_volume;

    float m_liquidDensity;     // kg/m^3
};