#include "EquipoLaptop.h"

EquipoLaptop::EquipoLaptop(string codigo, string modelo):Equipo(codigo,modelo)
{
}

EquipoLaptop::EquipoLaptop(string codigo) :Equipo(codigo,"")
{
}

EquipoLaptop::~EquipoLaptop()
{
}

string EquipoLaptop::toJson()
{
	stringstream ss;
	ss << "{\"codigo\":\""<<codigo<<"\",\"modelo\":\"" << modelo << "\",\"tipo\":\"laptop\",\"disponible\":" << disp << "}";
	return ss.str();
}
