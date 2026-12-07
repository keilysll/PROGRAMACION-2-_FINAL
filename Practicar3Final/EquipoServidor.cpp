#include "EquipoServidor.h"
EquipoServidor::EquipoServidor(string codigo, string modelo) :Equipo(codigo, modelo)
{
}

EquipoServidor::~EquipoServidor()
{
}

string EquipoServidor::toJson()
{
	stringstream ss;
	ss << "{\"codigo\":\"" << codigo << "\",\"modelo\":\"" << modelo << "\",\"tipo\":\"servidor\",\"disponible\":" << disp << "}";
	return ss.str();
}
