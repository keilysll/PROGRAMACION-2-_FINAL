#include "Transferencia.h"
Transferencia::Transferencia(int id, int fecha, int monto, int destino, int comision) :Movimiento(id, fecha, monto)
{
	this->destino = destino;
	this->comision = comision;
}
Transferencia::~Transferencia() 
{

}
int Transferencia::getDestino() 
{ 
	return destino; 
}
int Transferencia::getComision() 
{ 
	return comision; 
}
string Transferencia::tipo() 
{
	return "transferencia"; 
}
string Transferencia::toJson()
{
	stringstream ss;
	ss << "{\"id\":" << id << ",\"fecha\":" << fecha << ",\"tipo\":\"" << tipo() << "\",\"monto\":" << monto << ",\"destino\":" << destino << ",\"comision\":" << comision << "}";
	return ss.str();
}