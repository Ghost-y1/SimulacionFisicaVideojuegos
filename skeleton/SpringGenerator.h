#pragma once

#include "ForceGenerator.h"

class Particle;

class SpringGenerator : public ForceGenerator
{
public:
    SpringGenerator(Particle* p1, Particle* p2, float k, float restLength);

    Vector3D calculateForce(const Particle& particle, float dt) override;

    void setK(float k);
    float getK() const;

protected:
    Particle* m_p1;
    Particle* m_p2;
    float m_k;
    float m_restLength;
};