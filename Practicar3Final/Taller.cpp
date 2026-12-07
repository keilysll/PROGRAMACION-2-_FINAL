#include "Taller.h"

Taller::Taller(string nombre)
{
	this->nombre = nombre;
}

Taller::~Taller()
{
}

void Taller::operator+=(Equipo* e)
{
	if (equipos.buscar(e) != NULL)
		throw exception(("equipo "+e->getCodigo() + " ya registrado").c_str());
	equipos.registrar(e);
}

void Taller::registrarCliente(Cliente* c)
{
	clientes.registrar(c);
}

void Taller::asignar(string nomCliente, string codEquipo, int hrs)
{
	Equipo* e = equipos.buscar(new EquipoLaptop(codEquipo));
	if (e == NULL)
		throw exception(("equipo " + codEquipo + " no encontrado").c_str());
	
	Cliente* c = clientes.buscar(new ClienteParticular(nomCliente));
	if (c == NULL)
		throw exception(("cliente " + nomCliente + " no encontrado").c_str());


	if (e->getDisp() == "false")
	{
		throw exception(("equipo " + codEquipo + " no disponible").c_str());
	}

	if (dynamic_cast<ClienteParticular*>(c) != NULL && dynamic_cast<EquipoServidor*>(e) != NULL)
	{
		throw exception((nomCliente +" no puede reparar servidores").c_str());
	}

	bool esServidor = dynamic_cast<EquipoServidor*>(e) != NULL;
	if (hrs < 1 || hrs > c->HrsMaximas() || (esServidor && hrs != 2))
	{
		throw exception(("horas invalidas para el equipo " + codEquipo).c_str());
	}

	
	c->registrarOrden(new Orden(e->getCodigo(), hrs));
	e->setDisp("false");
}

void Taller::finalizar(string nomCliente, string equipo)
{
	Cliente* c = clientes.buscar(new ClienteParticular(nomCliente));
	if (c == NULL)
		throw exception(("cliente " + nomCliente + " no encontrado").c_str());

	c->retirarOrden(equipo);

	Equipo* e = equipos.buscar(new EquipoLaptop(equipo));
	if (e == NULL)
		throw exception(("equipo " + equipo + " no encontrado").c_str());

	e->setDisp("true");

	
}

int Taller::ordenesActivas()
{
	int n = 0;
	for (int i = 0; i < clientes.getTam(); i++)
	{
		n = n + clientes.obtener(i)->cantOrdenes();
	}
	return n;
}

int Taller::equiposDisponibles()
{
	int n = 0;
	for (int i = 0; i < equipos.getTam(); i++)
	{
		if (equipos.obtener(i)->getDisp() == "true")
		{
			n++;
		}
	}
	return n;
}

string Taller::toJson()
{
	stringstream ss;
	ss << "{\"nombre\":\"" << nombre << "\",\"equipos\":" << equipos.toJson(Equipo::toJsonPtr) << ",\"clientes\":"<<clientes.toJson(Cliente::toJsonPtr)<<"}";
	return ss.str();
}
