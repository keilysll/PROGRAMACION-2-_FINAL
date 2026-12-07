#include "Estacion.h"

Estacion::Estacion(string nombre, string zona)
{
	this->nombre = nombre;
	this->zona = zona;
}

Estacion::~Estacion()
{
}

void Estacion::operator+=(Cargador* c)
{
	cargadores.registrar(c);
	cargadores.ordenar(Cargador::ordenarPotenciaASC);
}

string Estacion::getNombre()
{
	return nombre;
}

Cargador* Estacion::operator[](int i)
{
	return cargadores[i];
}

bool Estacion::cargar(int id, string codCarg, string placaVeh, int kwh)
{
	Cargador* c = NULL;
	for (int i = 0; i < cargadores.getTam(); i++)
	{
		if (cargadores[i]->getCodigo() == codCarg)
		{
			c = cargadores[i];
			break;
		}
	}
	Vehiculo* v = SingletonVehiculos::getInst().operator[](placaVeh);
	if (!c || !v)
		return false;
	if (dynamic_cast<CargadorRapido*>(c) && dynamic_cast<Hibrido*>(v))
		return false;

	if (v->getCapacBateria() < kwh)
		return false;
	sesiones.registrar(new Sesion(id,c,v,kwh));
	sesiones.ordenar(Sesion::CmpCostoAsc);
	return true;
}

string Estacion::toString()
{
	cargadores.ordenar(Cargador::ordenarPotenciaASC);
	stringstream ss;
	ss << "{\"nombre\":\""<<nombre<<"\",\"zona\":\"" << zona << "\",\"cargadores\":"<<cargadores.toJson(Cargador::toStringPtr)<<",\"sesiones\":"<<sesiones.toJson(Sesion::toStringPtr)<<"}";
	return ss.str();
}

int Estacion::recaudacionTotal()
{
	int total = 0;
	for (int i = 0; i < sesiones.getTam(); i++)
	{
		total = total + sesiones[i]->getCosto();
	}
	return total;
}

int Estacion::energiaRapida()
{
	int total = 0;
	for (int i = 0; i < sesiones.getTam(); i++)
	{
		if (dynamic_cast<CargadorRapido*>(sesiones[i]->getCargador()))
		{
			total = total + sesiones[i]->getKwh();
		}
	}
	return total;
}

string Estacion::vehiculoQueMasCargo()
{
	Vehiculo* mejor = NULL;
	int maxEnerg = 0;
	for (int i = 0; i < sesiones.getTam(); i++)
	{
		Vehiculo* v = sesiones[i]->getVehiculo();
		int energia = 0;
		for (int j = 0; j < sesiones.getTam(); j++)
		{
			if (sesiones[j]->getVehiculo()->getPlaca() == v->getPlaca())
			{
				energia = energia + sesiones[j]->getKwh();
			}
		}
		if (energia > maxEnerg)
		{
			maxEnerg = energia;
			mejor = v;
		}
	}
	return mejor->toString();
}