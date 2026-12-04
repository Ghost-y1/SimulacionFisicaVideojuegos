#pragma once

#include "Scene.h"
#include "Particle.h"
#include "ParticleSystem.h"
#include "GravityGenerator.h"
#include "WindGenerator.h"
#include "AnchoredSpringGenerator.h"
#include "SpringGenerator.h"
#include "BungeeGenerator.h"
#include "TemporaryForceGenerator.h"
#include "BuoyancyGenerator.h"
#include "LiquidDragGenerator.h"
#include <vector>

class P4S_Scene : public Scene
{
public:
    explicit P4S_Scene(std::string name) : Scene(std::move(name)) {}

    void init() override;
    void update(double dt) override;
    void keyPress(unsigned char key, const physx::PxTransform& camera) override;
    void cleanup() override;

private:
    // Actividad 1
    ParticleSystem* m_anchorSystem = nullptr;
    Particle* m_anchorParticle = nullptr;
    GravityGenerator* m_gravity = nullptr;
    AnchoredSpringGenerator* m_anchorSpring = nullptr;
    TemporaryForceGenerator* m_pushForce = nullptr;

    physx::PxTransform m_anchorPose;
    RenderItem* m_anchorRender = nullptr;

    float m_springK = 30.0f;

    // Actividad 2
    ParticleSystem* m_springSystem = nullptr;
    Particle* m_springP1 = nullptr;
    Particle* m_springP2 = nullptr;
    SpringGenerator* m_spring = nullptr;

    ParticleSystem* m_bungeeSystem = nullptr;
    Particle* m_bungeeP1 = nullptr;
    Particle* m_bungeeP2 = nullptr;
    BungeeGenerator* m_bungee = nullptr;

    // Actividad 2 - Slinky
    ParticleSystem* m_slinkySystem = nullptr;
    std::vector<Particle*> m_slinkyParticles;
    std::vector<SpringGenerator*> m_slinkySprings;

    float m_slinkyK = 40.0f;

    // Actividad 3
    ParticleSystem* m_buoyancySystem = nullptr;
    Particle* m_floatParticle = nullptr;
    BuoyancyGenerator* m_buoyancy = nullptr;
    LiquidDragGenerator* m_liquidDrag = nullptr;

    physx::PxTransform m_waterPose;
    RenderItem* m_waterRender = nullptr;

    float m_liquidDensity = 1000.0f;
    float m_liquidViscosity = 300.0f;

    void setLiquid(float density, float viscosity);

    // Actividad opcional - Amortiguamiento
    ParticleSystem* m_dampingSystem = nullptr;
    std::vector<AnchoredSpringGenerator*> m_dampedSprings;

    void initSlinky();
    void initDamping();
};