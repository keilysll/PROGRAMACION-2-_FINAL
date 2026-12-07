#pragma once
#include"Equipo.h"
#include"EquipoLaptop.h"
#include"EquipoServidor.h"
#include"Lista.h"
#include"Cliente.h"
#include"ClienteParticular.h"
#include"ClienteEmpresa.h"
class Taller
{
private:
	string nombre;
	Lista<Equipo> equipos;
	Lista<Cliente> clientes;
public:
	Taller(string nombre);
	~Taller();
	void operator+=(Equipo* e);
	void registrarCliente(Cliente* c);
	void asignar(string nomCliente, string codEquipo, int hrs);
	void finalizar(string nomCliente, string equipo);
	template<class T> int contar();
	int ordenesActivas();
	int equiposDisponibles();
	string toJson();
};

template<class T>
inline int Taller::contar()
{
	int cont = 0;
	for (int i = 0; i < equipos.getTam(); i++)
	{
		if (dynamic_cast<T*>(equipos.obtener(i)))
		{
			cont++;
		}
	}
	return cont;
}
