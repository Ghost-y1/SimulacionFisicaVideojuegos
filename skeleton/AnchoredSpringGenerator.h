#pragma once

#include "ForceGenerator.h"

class AnchoredSpringGenerator : public ForceGenerator
{
public:
    AnchoredSpringGenerator(Vector3D anchor, float k, float restLength);

    Vector3D calculateForce(const Particle& particle, float dt) override;

    void increaseK(float value);
    void decreaseK(float value);
    float getK() const;

private:
    Vector3D m_anchor;
    float m_k;
    float m_restLength;
};