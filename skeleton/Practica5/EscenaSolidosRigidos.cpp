#include <ctype.h>
#include <iostream>
#include "EscenaSolidosRigidos.h"

EscenaSolidosRigidos::EscenaSolidosRigidos()
{
	_activa = false;
	_physics = nullptr;
	_scene = nullptr;
	_sistema = nullptr;
	_suelo = nullptr;
	_bloqueado = nullptr;
	_bloqueadoInerciaManual = nullptr;
}

EscenaSolidosRigidos::~EscenaSolidosRigidos()
{
}

void EscenaSolidosRigidos::init(PxPhysics* physics, PxScene* scene)
{
	_physics = physics;
	_scene = scene;
	_sistema = new SistemaSolidoRigido(physics, scene);
}

void EscenaSolidosRigidos::update(float t)
{
	if (!_activa) return;

	_sistema->update(t);
}

void EscenaSolidosRigidos::cleanup()
{
	delete _sistema; _sistema = nullptr;
	delete _suelo; _suelo = nullptr;
	delete _bloqueado; _bloqueado = nullptr;
	delete _bloqueadoInerciaManual; _bloqueadoInerciaManual = nullptr;
}

void EscenaSolidosRigidos::keyPress(unsigned char key)
{
	int tecla = toupper(key);
	if (tecla == 'Y') {
		_activa = !_activa;
		if (_activa) {
			std::cout << "1 gravedad, 2 caja, 3 suelo, 4 emisor, 5/6 densidad, F viento, T torbellino\n";
			std::cout << "7 caja PhysX, 9 caja manual, R cambiar eje, 8 aplicar par, 0 reiniciar\n";
			return;
		}
	}
	if (!_activa && tecla != 'Y') return;

	switch (tecla) {
	case 'Y':
	case '0':
		cleanup();
		_sistema = new SistemaSolidoRigido(_physics, _scene);
		_generando = false;
		_eje = 1;
		break;

	// Actividad 1 - Fuerzas
	case '1':
		_sistema->activarGravedad(true);
		std::cout << "Gravedad activa para las nuevas cajas\n";
		break;

	case '2':
	case 'F':
	case 'T':
	{
		// El emisor usa la ultima fuerza seleccionada
		_sistema->activarViento(tecla == 'F');
		_sistema->activarTorbellino(tecla == 'T');

		Vector3 pos(0.0f, 20.0f, 0.0f);
		Vector4 color(0.9f, 0.2f, 0.2f, 1.0f);
		if (tecla == 'F') {
			pos.x = -8.0f;
			color = Vector4(0.2f, 0.8f, 1.0f, 1.0f);
		}
		if (tecla == 'T') {
			pos = Vector3(5.0f, 5.0f, 0.0f);
			color = Vector4(0.9f, 0.3f, 0.9f, 1.0f);
		}

		float densidad = _sistema->getDensidad();
		_sistema->agregar(SistemaSolidoRigido::crearCajaDinamica(_physics, _scene, PxTransform(pos), Vector3(1.0f), densidad, color, 8.0f));
		break;
	}

	case '3':
		delete _suelo;
		_suelo = SistemaSolidoRigido::crearCajaEstatica(_physics, _scene, PxTransform(Vector3(0.0f)), Vector3(20.0f, 0.5f, 20.0f), Vector4(0.6f, 0.6f, 0.6f, 1.0f));
		break;

	case '4':
		_generando = !_generando;
		_sistema->activarGeneracion(_generando);
		break;

	case '5':
	case '6':
		_sistema->setDensidad(_sistema->getDensidad() * (tecla == '5' ? 1.5f : 1.0f / 1.5f));
		std::cout << "Densidad = " << _sistema->getDensidad() << std::endl;
		break;

	// Actividad 2 - Par e inercia
	case '7':
		delete _bloqueado;
		_bloqueado = SistemaSolidoRigido::crearCajaDinamica(_physics, _scene, PxTransform(Vector3(0.0f, 15.0f, 0.0f)), Vector3(3.0f, 0.3f, 1.0f), 1.0f, Vector4(0.2f, 0.9f, 0.2f, 1.0f));
		_bloqueado->bloquearTraslacion();
		break;

	case 'R':
		_eje = (_eje + 1) % 3;
		std::cout << "Eje = " << "XYZ"[_eje] << std::endl;
		break;

	case '8':
	{
		Vector3 par(0.0f);
		par[_eje] = 300.0f;
		if (_bloqueado) _bloqueado->aplicarParPuro(par);
		if (_bloqueadoInerciaManual) _bloqueadoInerciaManual->aplicarParPuro(par);
		break;
	}

	case '9':
	{
		delete _bloqueadoInerciaManual;
		Vector3 mitades(3.0f, 0.3f, 1.0f);
		float masa = 8.0f * mitades.x * mitades.y * mitades.z;
		Vector3 inercia = SolidoRigido::calcularInerciaCaja(masa, mitades);
		_bloqueadoInerciaManual = SistemaSolidoRigido::crearCajaDinamicaInerciaManual(_physics, _scene, PxTransform(Vector3(10.0f, 15.0f, 0.0f)), mitades, masa, inercia, Vector4(0.9f, 0.9f, 0.2f, 1.0f));
		_bloqueadoInerciaManual->bloquearTraslacion();
		break;
	}
	}
}
