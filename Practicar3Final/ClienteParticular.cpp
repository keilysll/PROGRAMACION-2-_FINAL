#include "ClienteParticular.h"

ClienteParticular::ClienteParticular(string nombre):Cliente(nombre)
{
}

ClienteParticular::~ClienteParticular()
{
}

int ClienteParticular::HrsMaximas()
{
	return 5;
}

string ClienteParticular::toJson()
{
	stringstream ss;
	ss << "{\"nombre\":\""<<nombre<<"\",\"tipo\":\"particular\",\"ordenes\":"<<ordenes.toJson(Orden::toJsonPtr)<<"}";
	return ss.str();
}
