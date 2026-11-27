#include "P4S_Scene.h"

#include <iostream>

void P4S_Scene::init()
{

    // GENERADORES COMUNES

    m_gravity = new GravityGenerator(Vector3D(0.0f, -9.8f, 0.0f));
    // ACTIVIDAD 1 - MUELLE CON PUNTO FIJO

    m_anchorSystem = new ParticleSystem();

    Vector3D anchorPos(-10.0f, 8.0f, 0.0f);

    m_anchorPose = physx::PxTransform(anchorPos.toPxVec3());
    m_anchorRender = new RenderItem(
        CreateShape(physx::PxBoxGeometry(0.3f, 0.3f, 0.3f)),
        &m_anchorPose,
        Vector4(1.0f, 1.0f, 1.0f, 1.0f)
    );

    m_anchorParticle = new Particle(
        Vector3D(-10.0f, 3.0f, 0.0f),
        Vector3D(),
        Vector3D(),
        0.35f,
        1.0f,
        Vector4(1.0f, 0.0f, 0.0f, 1.0f),
        0.999f,
        1000.0f
    );

    m_anchorSpring = new AnchoredSpringGenerator(anchorPos, m_springK, 5.0f);
    m_pushForce = new TemporaryForceGenerator(Vector3D(80.0f, 0.0f, 0.0f));

    m_anchorSystem->addParticle(m_anchorParticle);
    m_anchorSystem->addForceGenerator(m_gravity);
    m_anchorSystem->addForceGenerator(m_anchorSpring);
    m_anchorSystem->addForceGenerator(m_pushForce);

    // ACTIVIDAD 2 - DOS PARTICULAS CON MUELLE

    m_springSystem = new ParticleSystem();

    m_springP1 = new Particle(
        Vector3D(0.0f, 6.0f, 0.0f),
        Vector3D(),
        Vector3D(),
        0.35f,
        1.0f,
        Vector4(0.0f, 1.0f, 0.0f, 1.0f),
        0.999f,
        1000.0f
    );

    m_springP2 = new Particle(
        Vector3D(4.0f, 6.0f, 0.0f),
        Vector3D(),
        Vector3D(),
        0.35f,
        2.0f,
        Vector4(0.0f, 0.5f, 1.0f, 1.0f),
        0.999f,
        1000.0f
    );

    m_spring = new SpringGenerator(m_springP1, m_springP2, 25.0f, 3.0f);

    m_springSystem->addParticle(m_springP1);
    m_springSystem->addParticle(m_springP2);
    //m_springSystem->addForceGenerator(m_gravity);
    m_springSystem->addForceGenerator(m_spring);

    // ACTIVIDAD 2 - GOMA ELASTICA

    m_bungeeSystem = new ParticleSystem();

    m_bungeeP1 = new Particle(
        Vector3D(0.0f, 6.0f, -10.0f),
        Vector3D(),
        Vector3D(),
        0.35f,
        1.0f,
        Vector4(1.0f, 0.5f, 0.0f, 1.0f),
        0.999f,
        1000.0f
    );

    m_bungeeP2 = new Particle(
        Vector3D(6.0f, 6.0f, -10.0f),
        Vector3D(),
        Vector3D(),
        0.35f,
        1.0f,
        Vector4(1.0f, 1.0f, 0.0f, 1.0f),
        0.999f,
        1000.0f
    );

    m_bungee = new BungeeGenerator(m_bungeeP1, m_bungeeP2, 20.0f, 3.0f);

    m_bungeeSystem->addParticle(m_bungeeP1);
    m_bungeeSystem->addParticle(m_bungeeP2);
    //m_bungeeSystem->addForceGenerator(m_gravity);
    m_bungeeSystem->addForceGenerator(m_bungee);

    // ACTIVIDAD 3 - FLOTACION

    m_buoyancySystem = new ParticleSystem();

    float waterHeight = 0.0f;

    m_waterPose = physx::PxTransform(Vector3D(10.0f, waterHeight, 0.0f).toPxVec3());
    m_waterRender = new RenderItem(
        CreateShape(physx::PxBoxGeometry(6.0f, 0.1f, 6.0f)),
        &m_waterPose,
        Vector4(0.0f, 0.3f, 1.0f, 0.5f)
    );

    m_floatParticle = new Particle(
        Vector3D(10.0f, 2.0f, 0.0f),
        Vector3D(),
        Vector3D(),
        0.5f, 500.0f,
        Vector4(1.0f, 0.0f, 1.0f, 1.0f),
        0.995f, 1000.0f, true, ParticleShape::Box
    );

    m_buoyancy = new BuoyancyGenerator(waterHeight, 1.0f, 1.0f, m_liquidDensity);

    m_buoyancySystem->addParticle(m_floatParticle);
    m_buoyancySystem->addForceGenerator(m_gravity);
    m_buoyancySystem->addForceGenerator(m_buoyancy);

    std::cout << "P4 controles:" << std::endl;
    std::cout << "P = empujar particula del muelle" << std::endl;
    std::cout << "+ = aumentar k" << std::endl;
    std::cout << "- = reducir k" << std::endl;

    std::cout << "n = aumentar densidad liquido" << std::endl;
    std::cout << "m = reducir densidad liquido" << std::endl;
}

void P4S_Scene::update(double dt)
{
    float deltaTime = (float)dt;

    if (m_anchorSystem)
        m_anchorSystem->update(deltaTime);

    if (m_springSystem)
        m_springSystem->update(deltaTime);

    if (m_bungeeSystem)
        m_bungeeSystem->update(deltaTime);

    if (m_buoyancySystem)
        m_buoyancySystem->update(deltaTime);
}

void P4S_Scene::keyPress(
    unsigned char key,
    const physx::PxTransform& camera
)
{
    if (key == 'p' || key == 'P')
    {
        m_pushForce->activate(0.3f);
        std::cout << "Fuerza temporal aplicada" << std::endl;
    }

    if (key == '+')
    {
        m_springK += 10.0f;
        m_anchorSpring->increaseK(10.0f);
        m_spring->setK(m_springK);

        std::cout << "k = " << m_springK << std::endl;
    }

    if (key == '-')
    {
        m_springK -= 10.0f;

        if (m_springK < 0.0f)
            m_springK = 0.0f;

        m_anchorSpring->decreaseK(10.0f);
        m_spring->setK(m_springK);

        std::cout << "k = " << m_springK << std::endl;
    }

    if (key == 'n' || key == 'N') {
        m_liquidDensity += 50.0f;
        m_buoyancy->setLiquidDensity(m_liquidDensity);
        std::cout << "DENSIDAD piscina = " << m_liquidDensity << std::endl;
    }
    if (key == 'm' || key == 'M') {
        m_liquidDensity -= 50.0f;
        m_buoyancy->setLiquidDensity(m_liquidDensity);
        std::cout << "DENSIDAD piscina = " << m_liquidDensity << std::endl;
    }
}

void P4S_Scene::cleanup()
{
    delete m_anchorSystem;
    delete m_springSystem;
    delete m_bungeeSystem;
    delete m_buoyancySystem;

    m_anchorSystem = nullptr;
    m_springSystem = nullptr;
    m_bungeeSystem = nullptr;
    m_buoyancySystem = nullptr;

    // Los sistemas destruyen las partículas, pero no los generadores
    m_anchorParticle = nullptr;
    m_springP1 = nullptr;
    m_springP2 = nullptr;
    m_bungeeP1 = nullptr;
    m_bungeeP2 = nullptr;
    m_floatParticle = nullptr;

    delete m_anchorSpring;
    delete m_pushForce;
    delete m_spring;
    delete m_bungee;
    delete m_buoyancy;
    delete m_gravity;

    m_anchorSpring = nullptr;
    m_pushForce = nullptr;
    m_spring = nullptr;
    m_bungee = nullptr;
    m_buoyancy = nullptr;
    m_gravity = nullptr;

    if (m_anchorRender)
    {
        m_anchorRender->release();
        m_anchorRender = nullptr;
    }

    if (m_waterRender)
    {
        m_waterRender->release();
        m_waterRender = nullptr;
    }
}