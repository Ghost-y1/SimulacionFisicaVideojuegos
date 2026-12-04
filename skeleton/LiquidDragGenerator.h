#pragma once

#include "WindGenerator.h"

class LiquidDragGenerator : public WindGenerator
{
public:
    LiquidDragGenerator(float waterHeight, float objectHeight, float k1);

    Vector3D calculateForce(const Particle& particle, float dt) override;
    void setViscosity(float k1);

private:
    float m_waterHeight;
    float m_objectHeight;
};