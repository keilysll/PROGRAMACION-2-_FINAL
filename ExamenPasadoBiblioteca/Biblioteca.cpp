#include "Biblioteca.h"
Biblioteca::Biblioteca(string nombre)
{
	this->nombre = nombre;
	this->totalMultas = 0;
}

Biblioteca::~Biblioteca()
{
}

string Biblioteca::getNombre()
{
	return nombre;
}

void Biblioteca::operator+=(Material* m)
{
	materiales.registrar(m);
}

string Biblioteca::toJson()
{
	stringstream ss;
	ss << "{\"nombre\":\""<<nombre<<"\",\"materiales\":"<<materiales.toJson(Material::toJsonPtr)<<"}";
	return ss.str();
}

double Biblioteca::prestar(string codigo, int diasUsados)
{
	Material* m = materiales.buscar(new Libro(codigo));
	if (m == NULL)
		throw exception(("material no encontrado: " + codigo).c_str());

	int multa = 0;

	if (m->diasPrestamoMax() < diasUsados)
	{
		multa = (diasUsados - m->diasPrestamoMax()) * 5;
	}
	totalMultas = totalMultas + multa;
	return multa;
}

double Biblioteca::getTotalMultas()
{
	return totalMultas;
}

int Biblioteca::detalleLibro(string codigo)
{
	Material* m = materiales.buscar(new Libro(codigo));
	Libro* l = dynamic_cast<Libro*>(m);
	if (l == NULL)
	{
		throw exception((codigo +" no es un libro").c_str());
	}
	return l->getNroPag();
}
