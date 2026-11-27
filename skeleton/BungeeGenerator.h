#pragma once

#include "SpringGenerator.h"

class BungeeGenerator : public SpringGenerator
{
public:
    BungeeGenerator(Particle* p1, Particle* p2, float k, float restLength);

    Vector3D calculateForce(const Particle& particle, float dt) override;
};