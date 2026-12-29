#include "VientoSR.h"

VientoSR::VientoSR(Vector3 vel)
{
	_vel = vel;
}

void VientoSR::updateForce(SolidoRigido* solido)
{
	PxRigidDynamic* d = solido->comprobarDinamico();
	if (!d) return;

	// El viento empuja segun la velocidad relativa
	Vector3 relativa = _vel - d->getLinearVelocity();
	d->addForce(relativa * 4.0f);
}
