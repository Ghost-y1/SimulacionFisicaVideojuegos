#include "TorbellinoSR.h"

TorbellinoSR::TorbellinoSR(Vector3 centro, float intensidad)
{
	_centro = centro;
	_intensidad = intensidad;
}

void TorbellinoSR::updateForce(SolidoRigido* solido)
{
	PxRigidDynamic* d = solido->comprobarDinamico();
	if (!d) return;

	// Giro alrededor de Y y empuje hacia arriba
	Vector3 radio = solido->getPosicion() - _centro;
	radio.y = 0.0f;
	Vector3 eje(0.0f, 1.0f, 0.0f);
	Vector3 tangente = eje.cross(radio).getNormalized();

	// Atraemos la caja hacia el eje para que no salga disparada
	Vector3 fuerza = (tangente + eje * 2.0f) * _intensidad - radio * 12.0f;
	d->addForce(fuerza - d->getLinearVelocity() * 6.0f);
}
