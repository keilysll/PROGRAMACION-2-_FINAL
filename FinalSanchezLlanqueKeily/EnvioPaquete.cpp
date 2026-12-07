#include "EnvioPaquete.h"

EnvioPaquete::EnvioPaquete(int id, string ruta, int gramos):Envio(id,ruta)
{
	this->gramos = gramos/1000;
}

EnvioPaquete::EnvioPaquete(int id) :Envio(id, " ")
{
}

EnvioPaquete::~EnvioPaquete()
{
}

int EnvioPaquete::getGramos()
{
	return gramos;
}

string EnvioPaquete::toJson()
{
	stringstream ss;
	ss << "{\"id\":"<<id<<",\"ruta\":\"" << id << "\",\"tipo\":\"paquete\",\"gramos\":" << id << ",\"costo\":"<<costo<<",\"cancelado\":" << cancelado << "}";
	return ss.str();
}
