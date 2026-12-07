#pragma once
#include"Material.h"
#include"Libro.h"
#include"Revista.h"
#include"ListaEnlazada.h"
class Biblioteca
{
private:
	string nombre;
	ListaEnlazada<Material> materiales;
	double totalMultas;
public:
	Biblioteca(string nombre);
	~Biblioteca();
	string getNombre();
	void operator+=(Material* m);
	string toJson();
	double prestar(string codigo,int diasUsados);
	double getTotalMultas();
	int detalleLibro(string codigo);

};

