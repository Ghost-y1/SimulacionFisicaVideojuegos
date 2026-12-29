#pragma once
#include <vector>
#include <random>
#include "SolidoRigido.h"
#include "GravedadSR.h"
#include "VientoSR.h"
#include "TorbellinoSR.h"
#include "RegistroFuerzasSR.hpp"

// Gestiona un conjunto de solidos rigidos: los genera automaticamente, les activa las fuerzas
// del sistema y los elimina cuando mueren. Es el equivalente a vuestro ParticleSystem.
class SistemaSolidoRigido {
public:
	SistemaSolidoRigido(PxPhysics* physics, PxScene* scene);
	~SistemaSolidoRigido();

	// Genera (si toca), aplica fuerzas y limpia los solidos muertos. Llamadlo cada frame antes de gScene->simulate().
	void update(float t);

	// Cada caja conserva las fuerzas que tenia al crearla
	void agregar(SolidoRigido* solido);

	void activarGeneracion(bool activa);
	void setDensidad(float densidad);
	inline float getDensidad() const { return _densidad; }

	void activarGravedad(bool activa);
	void activarTorbellino(bool activa) { _torbellinoActivo = activa; }
	void activarViento(bool activa, Vector3 vel = Vector3(20.0f, 0.0f, 0.0f));

	inline const std::vector<SolidoRigido*>& getSolidos() const { return _solidos; }

	// Creacion de solidos rigidos (los generadores de fuerza solo se encargan de aplicarles fuerzas).
	static SolidoRigido* crearCajaDinamica(PxPhysics* physics, PxScene* scene, PxTransform pose, Vector3 mitades, float densidad, Vector4 color, float vidaMax = -1.0f);
	static SolidoRigido* crearCajaEstatica(PxPhysics* physics, PxScene* scene, PxTransform pose, Vector3 mitades, Vector4 color);
	static SolidoRigido* crearCajaDinamicaInerciaManual(PxPhysics* physics, PxScene* scene, PxTransform pose, Vector3 mitades, float masa, Vector3 inercia, Vector4 color, float vidaMax = -1.0f);

protected:
	// Genera un nuevo solido en una posicion con dispersion uniforme y con una velocidad que sigue una
	// distribucion gaussiana (media y desviacion tipica definidas como constantes dentro de la funcion).
	void generadorSR();

	PxPhysics* _physics;
	PxScene* _scene;

	std::vector<SolidoRigido*> _solidos;

	RegistroFuerzasSR _registro;
	GravedadSR _gravedad;
	VientoSR _viento;
	TorbellinoSR _torbellino;

	bool _generando;
	float _frecuencia; // segundos entre generaciones
	float _tiempoDesdeUltimo;
	float _densidad;

	bool _gravedadActiva;
	bool _vientoActivo;
	bool _torbellinoActivo = false;

	Vector3 _origen;
	Vector3 _velocidadMedia;

	std::mt19937 _rng;
	std::uniform_real_distribution<float> _u;
};
