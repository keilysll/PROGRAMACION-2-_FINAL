#include "ReservaApartamento.h"

ReservaApartamento::ReservaApartamento(int id, int fecha, int noches, int tarifa, int limpiezaFija):Reserva(id,fecha,noches,tarifa)
{
	this->limpiezaFija = limpiezaFija;
}

ReservaApartamento::~ReservaApartamento()
{
}

int ReservaApartamento::getLimpieza()
{
	return limpiezaFija;
}

string ReservaApartamento::toJson()
{
	stringstream ss;
	ss << "{\"id\":"<<id<<",\"fecha\":" << fecha<< ",\"noches\":" << noches << ",\"tipo\":\"apartamento\",\"total\":" << total() << ",\"limpiezaFija\":" << limpiezaFija << ",\"cancelada\":" << cancelada << "}";
	return ss.str();
}

int ReservaApartamento::total()
{
	return (noches*tarifa) + limpiezaFija;
}
