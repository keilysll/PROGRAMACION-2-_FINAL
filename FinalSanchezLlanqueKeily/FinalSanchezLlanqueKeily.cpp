/*
Una empresa de encomiendas envia paquetes y documentos entre ciudades por rutas terrestres
y aereas. Se debe considerar:

- Implementar una clase plantilla Lista<T> (un solo tipo parametrizado) que almacena punteros
  T* en orden de llegada y es duena de sus elementos (los libera al destruirse).
  El tipo T debe proveer: string getClave() const  y  string toJson() const.
	* void agregar(T* valor): si ya existe la clave libera valor y lanza "clave duplicada: <clave>".
	* T* buscar(string clave): si no existe lanza "clave no encontrada: <clave>".
	* void eliminar(string clave): quita y libera el elemento; si no existe lanza
	  "clave no encontrada: <clave>".
	* int size(); T* obtener(int posicion).
	* string toJson(): "[" + valor->toJson() de cada elemento separados por "," + "]".
- Una RedDeRutas unica (Singleton) con las rutas, guardadas en una Lista por codigo:
  getInst(), registrar(ruta), buscar(codigo), retirar(codigo), limpiar(), toJson().


	* RutaTerrestre(codigo, precioKg): sin limite de peso, no transporta documentos.
	* RutaAerea(codigo, precioKg): paquetes de hasta 20000 gramos y documentos.
	* 
	* RutaExpress(codigo, precioKg, recargo): hereda de RutaAerea (mismas reglas) y suma un
	  recargo fijo a cada envio. Su JSON incluye "recargo".


- Envios:
	* EnvioPaquete(id, ruta, gramos): cuesta precioKg por cada kilo o fraccion
	  (2100 gramos = 3 kilos).

	* EnvioDocumento(id, ruta): cuesta precioKg (tarifa plana).
	En una RutaExpress ambos suman el recargo.



- Clientes (clase abstracta Cliente):
	* ClienteContado(nombre, saldo): paga el costo con su saldo.
	* ClienteFrecuente(nombre, saldo): paga con su saldo, con 10% de descuento solo en los
	  paquetes: costo - costo / 10 (division entera). Los documentos pagan precio completo.
- enviar(envio) en el cliente valida en este orden:
	1. paquete con gramos > 0: "peso invalido en el envio <id>"
	2. la ruta existe en la red (excepcion de la Lista)
	3. la ruta acepta el envio:
	   "la ruta <r> no transporta documentos"
	   "el envio <id> excede el peso para la ruta <r>"
	4. "saldo insuficiente de <cliente> para el envio <id>"
  Si el envio es valido se cobra (se guarda lo cobrado como "costo") y se agrega a sus envios.
  Si falla no se modifica nada y el envio se libera.
- cancelar(id) en el cliente:
	   "envio <id> no encontrado en <cliente>"
	   "el envio <id> ya fue cancelado"
  Se devuelve lo cobrado al saldo. El envio queda en el detalle con "cancelado":true.
- Un Courier(nombre) con clientes en una Lista por nombre (operator+=):
  enviar(cliente, envio) y cancelar(cliente, id).
- Reportes (los envios cancelados NO cuentan):
	* ingresoTotal(): suma de lo cobrado.
	* gramosTransportados(): suma de gramos de los paquetes.
	* documentosEnviados(): cantidad de documentos.
	* contar<T>(): clientes cuyo tipo real es T o deriva de T.
Los tipos de ruta, envio y cliente se distinguen con dynamic_cast<> (no con tipo()).
*/
//#include "Courier.h"
#include"RedDeRutas.h"
using namespace std;
// Red base usada en varias preguntas
void cargarRutas()
{
	RedDeRutas::getInst().limpiar();
	// RutaTerrestre(codigo, Bs por kilo)
	RedDeRutas::getInst().registrar(new RutaTerrestre("LPZ-ORU", 4));
	// RutaAerea(codigo, Bs por kilo)
	RedDeRutas::getInst().registrar(new RutaAerea("LPZ-SCZ", 10));
	// RutaExpress(codigo, Bs por kilo, recargo por envio)
	RedDeRutas::getInst().registrar(new RutaExpress("LPZ-CBBA", 12, 15));
}

int pregunta1()
{
	cout << "----Pregunta 1----" << endl;
	cout<< "[{\"codigo\":\"LPZ-SCZ\",\"tipo\":\"aerea\",\"precioKg\":10},{\"codigo\":\"LPZ-CBBA\",\"tipo\":\"express\",\"precioKg\":12,\"recargo\":15}] 2 LPZ-CBBA" <<endl;
	string error1, error2;
	// Lista local (no es la de la red)
	Lista<Ruta> l;
	try {
		l.agregar(new RutaAerea("LPZ-SCZ", 10));
		l.agregar(new RutaTerrestre("LPZ-ORU", 4));
		l.agregar(new RutaExpress("LPZ-CBBA", 12, 15));
		l.agregar(new RutaTerrestre("LPZ-SCZ", 3));
	}
	catch (exception& e) {
		error1 = e.what();
	}
	try {
		l.eliminar("LPZ-ORU");
		l.eliminar("LPZ-TJA");
	}
	catch (exception& e) {
		error2 = e.what();
	}
	string result = l.toJson() + " " + to_string(l.size()) + " " + l.obtener(1)->getCodigo();
	cout << result << endl;
	cout << error1 << endl;
	cout << error2 << endl;
	if (error1 == "clave duplicada: LPZ-SCZ" && error2 == "clave no encontrada: LPZ-TJA"
		&& result == "[{\"codigo\":\"LPZ-SCZ\",\"tipo\":\"aerea\",\"precioKg\":10},{\"codigo\":\"LPZ-CBBA\",\"tipo\":\"express\",\"precioKg\":12,\"recargo\":15}] 2 LPZ-CBBA")
	{
		cout << "Resultado: correcto" << endl;
		return 15;
	}
	cout << "Resultado: incorrecto" << endl;
	return 0;
}
#include"ClienteContado.h"
#include"Cliente.h"
#include"ClienteFrecuente.h"
int pregunta2()
{
	cout << "----Pregunta 2----" << endl;
	cout <<"ESPERADO: {\"nombre\":\"ana\",\"tipo\":\"contado\",\"saldo\":135,\"envios\":[{\"id\":1,\"ruta\":\"LPZ-ORU\",\"tipo\":\"paquete\",\"gramos\":25500,\"costo\":104,\"cancelado\":false},{\"id\":2,\"ruta\":\"LPZ-SCZ\",\"tipo\":\"documento\",\"costo\":10,\"cancelado\":false},{\"id\":3,\"ruta\":\"LPZ-CBBA\",\"tipo\":\"paquete\",\"gramos\":2100,\"costo\":51,\"cancelado\":false}]}" << endl;
	string error1, error2, error3, error4, error5, error6;
	ClienteContado ana("ana", 300);
	try {
		cargarRutas();
		// terrestre sin limite de peso: 26 kilos * 4 = 104
		ana.enviar(new EnvioPaquete(1, "LPZ-ORU", 25500));
		ana.enviar(new EnvioDocumento(2, "LPZ-SCZ"));
		// express: 3 kilos * 12 + 15 = 51
		ana.enviar(new EnvioPaquete(3, "LPZ-CBBA", 2100));
		ana.enviar(new EnvioDocumento(4, "LPZ-ORU"));
	}
	catch (exception& e) {
		error1 = e.what();
	}
	try {
		ana.enviar(new EnvioPaquete(5, "LPZ-SCZ", 20001));
	}
	catch (exception& e) {
		error2 = e.what();
	}
	try {
		// 14 kilos * 10 = 140 > 135
		ana.enviar(new EnvioPaquete(6, "LPZ-SCZ", 14000));
	}
	catch (exception& e) {
		error3 = e.what();
	}
	try {
		ana.enviar(new EnvioPaquete(7, "LPZ-ORU", 0));
	}
	catch (exception& e) {
		error4 = e.what();
	}
	try {
		// la express hereda el limite de peso de la aerea
		ana.enviar(new EnvioPaquete(9, "LPZ-CBBA", 20500));
	}
	catch (exception& e) {
		error6 = e.what();
	}
	try {
		RedDeRutas::getInst().retirar("LPZ-SCZ");
		ana.enviar(new EnvioDocumento(8, "LPZ-SCZ"));
	}
	catch (exception& e) {
		error5 = e.what();
	}
	string result = RedDeRutas::getInst().toJson() + ana.toJson();
	cout << result << endl;
	cout << error1 << endl;
	cout << error2 << endl;
	cout << error3 << endl;
	cout << error4 << endl;
	cout << error5 << endl;
	cout << error6 << endl;
	if (error1 == "la ruta LPZ-ORU no transporta documentos"
		&& error2 == "el envio 5 excede el peso para la ruta LPZ-SCZ"
		&& error3 == "saldo insuficiente de ana para el envio 6"
		&& error4 == "peso invalido en el envio 7"
		&& error5 == "clave no encontrada: LPZ-SCZ"
		&& error6 == "el envio 9 excede el peso para la ruta LPZ-CBBA"
		&& result == "{\"rutas\":[{\"codigo\":\"LPZ-ORU\",\"tipo\":\"terrestre\",\"precioKg\":4},{\"codigo\":\"LPZ-CBBA\",\"tipo\":\"express\",\"precioKg\":12,\"recargo\":15}]}"
		"{\"nombre\":\"ana\",\"tipo\":\"contado\",\"saldo\":135,\"envios\":[{\"id\":1,\"ruta\":\"LPZ-ORU\",\"tipo\":\"paquete\",\"gramos\":25500,\"costo\":104,\"cancelado\":false},{\"id\":2,\"ruta\":\"LPZ-SCZ\",\"tipo\":\"documento\",\"costo\":10,\"cancelado\":false},{\"id\":3,\"ruta\":\"LPZ-CBBA\",\"tipo\":\"paquete\",\"gramos\":2100,\"costo\":51,\"cancelado\":false}]}")
	{
		cout << "Resultado: correcto" << endl;
		return 15;
	}
	cout << "Resultado: incorrecto" << endl;
	return 0;
}
/*
int pregunta3()
{
	cout << "----Pregunta 3----" << endl;
	string error1, error2, error3;
	ClienteFrecuente luis("luis", 200);
	try {
		cargarRutas();
		// justo el limite aereo: 20 kilos * 10 = 200; con descuento 200 - 20 = 180
		luis.enviar(new EnvioPaquete(1, "LPZ-SCZ", 20000));
		// documento sin descuento: 12 + 15 = 27 > 20
		luis.enviar(new EnvioDocumento(2, "LPZ-CBBA"));
	}
	catch (exception& e) {
		error1 = e.what();
	}
	try {
		// devuelve 180 -> saldo 200
		luis.cancelar(1);
		luis.cancelar(1);
	}
	catch (exception& e) {
		error2 = e.what();
	}
	try {
		luis.enviar(new EnvioDocumento(3, "LPZ-CBBA"));
		// 1 kilo * 12 + 15 = 27; con descuento 27 - 2 = 25
		luis.enviar(new EnvioPaquete(4, "LPZ-CBBA", 999));
		// 4 kilos * 4 = 16; con descuento 16 - 1 = 15
		luis.enviar(new EnvioPaquete(5, "LPZ-ORU", 3001));
		luis.cancelar(8);
	}
	catch (exception& e) {
		error3 = e.what();
	}
	string result = luis.toJson();
	cout << result << endl;
	cout << error1 << endl;
	cout << error2 << endl;
	cout << error3 << endl;
	if (error1 == "saldo insuficiente de luis para el envio 2"
		&& error2 == "el envio 1 ya fue cancelado"
		&& error3 == "envio 8 no encontrado en luis"
		&& result == "{\"nombre\":\"luis\",\"tipo\":\"frecuente\",\"saldo\":133,\"envios\":[{\"id\":1,\"ruta\":\"LPZ-SCZ\",\"tipo\":\"paquete\",\"gramos\":20000,\"costo\":180,\"cancelado\":true},{\"id\":3,\"ruta\":\"LPZ-CBBA\",\"tipo\":\"documento\",\"costo\":27,\"cancelado\":false},{\"id\":4,\"ruta\":\"LPZ-CBBA\",\"tipo\":\"paquete\",\"gramos\":999,\"costo\":25,\"cancelado\":false},{\"id\":5,\"ruta\":\"LPZ-ORU\",\"tipo\":\"paquete\",\"gramos\":3001,\"costo\":15,\"cancelado\":false}]}")
	{
		cout << "Resultado: correcto" << endl;
		return 35;
	}
	cout << "Resultado: incorrecto" << endl;

	return 0;
}
/*
int pregunta4()
{
	cout << "----Pregunta 4----" << endl;
	string error1, error2, error3;
	// Crear courier(nombre)
	Courier c("RapiEnvio");
	int ingreso = -1, gramos = -1, documentos = -1, contado = -1, frecuentes = -1, clientes = -1;
	string result;
	try {
		cargarRutas();
		c += new ClienteContado("rosa", 500);
		c += new ClienteFrecuente("beto", 300);
		c += new ClienteContado("ana", 100);
		c += new ClienteFrecuente("rosa", 50);
	}
	catch (exception& e) {
		error1 = e.what();
	}
	try {
		c.enviar("rosa", new EnvioPaquete(1, "LPZ-ORU", 10000));
		c.enviar("rosa", new EnvioDocumento(2, "LPZ-SCZ"));
		// 5 kilos * 12 + 15 = 75; con descuento 75 - 7 = 68
		c.enviar("beto", new EnvioPaquete(3, "LPZ-CBBA", 5000));
		c.enviar("beto", new EnvioDocumento(4, "LPZ-CBBA"));
		// 9 kilos * 10 = 90
		c.enviar("ana", new EnvioPaquete(5, "LPZ-SCZ", 8500));
		c.enviar("ana", new EnvioDocumento(6, "LPZ-SCZ"));
		c.cancelar("rosa", 1);
		c.enviar("juan", new EnvioDocumento(7, "LPZ-SCZ"));
	}
	catch (exception& e) {
		error2 = e.what();
	}
	try {
		ingreso = c.ingresoTotal();
		gramos = c.gramosTransportados();
		documentos = c.documentosEnviados();
		contado = c.contar<ClienteContado>();
		frecuentes = c.contar<ClienteFrecuente>();
		clientes = c.contar<Cliente>();
		result = c.toJson();
	}
	catch (exception& e) {
		error3 = e.what();
	}
	cout << result << endl;
	cout << "ingresoTotal: " << ingreso << " gramosTransportados: " << gramos << " documentosEnviados: " << documentos << endl;
	cout << "contado: " << contado << " frecuentes: " << frecuentes << " clientes: " << clientes << endl;
	cout << error1 << endl;
	cout << error2 << endl;
	cout << error3 << endl;
	if (error1 == "clave duplicada: rosa" && error2 == "clave no encontrada: juan" && error3 == ""
		&& ingreso == 205 && gramos == 13500 && documentos == 3
		&& contado == 2 && frecuentes == 1 && clientes == 3
		&& result == "{\"nombre\":\"RapiEnvio\",\"clientes\":["
		"{\"nombre\":\"rosa\",\"tipo\":\"contado\",\"saldo\":490,\"envios\":[{\"id\":1,\"ruta\":\"LPZ-ORU\",\"tipo\":\"paquete\",\"gramos\":10000,\"costo\":40,\"cancelado\":true},{\"id\":2,\"ruta\":\"LPZ-SCZ\",\"tipo\":\"documento\",\"costo\":10,\"cancelado\":false}]},"
		"{\"nombre\":\"beto\",\"tipo\":\"frecuente\",\"saldo\":205,\"envios\":[{\"id\":3,\"ruta\":\"LPZ-CBBA\",\"tipo\":\"paquete\",\"gramos\":5000,\"costo\":68,\"cancelado\":false},{\"id\":4,\"ruta\":\"LPZ-CBBA\",\"tipo\":\"documento\",\"costo\":27,\"cancelado\":false}]},"
		"{\"nombre\":\"ana\",\"tipo\":\"contado\",\"saldo\":0,\"envios\":[{\"id\":5,\"ruta\":\"LPZ-SCZ\",\"tipo\":\"paquete\",\"gramos\":8500,\"costo\":90,\"cancelado\":false},{\"id\":6,\"ruta\":\"LPZ-SCZ\",\"tipo\":\"documento\",\"costo\":10,\"cancelado\":false}]}]}")
	{
		cout << "Resultado: correcto" << endl;
		return 35;
	}
	cout << "Resultado: incorrecto" << endl;
	return 0;
}
*/
int main()
{
	int nota = pregunta1() + pregunta2();// +pregunta3() + pregunta4();
	cout << endl;
	cout << "====================" << endl;
	cout << "===> NOTA: " << nota << "/100" << endl;
	cout << "====================" << endl;
	system("pause");
	return 0;
}
