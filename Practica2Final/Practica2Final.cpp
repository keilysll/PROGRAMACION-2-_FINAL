/*
================================================================================
EXAMEN FINAL AVANZADO - PROGRAMACION 2
================================================================================
Contexto general:
Sistema de gestion de reservas, check-in, upgrades, penalidades y liquidaciones
para una cadena de hoteles y apartamentos ejecutivos en C++.

Jerarquia de Reserva (abstracta):
- ReservaEstandar(id, fecha, noches, tarifaNoche)
- ReservaSuite(id, fecha, noches, tarifaNoche, extraSpa)
- ReservaApartamento(id, fecha, noches, tarifaNoche, limpiezaFija)
- ReservaCorporativa(id, fecha, noches, tarifaNoche, extraSpa, rucEmpresa):
  hereda de ReservaSuite (misma logica de base/extraSpa y mismo criterio de
  upgrade/penalidad, pero incluye "rucEmpresa" en JSON y permite facturacion
  con credito/limite).

Jerarquia de Habitacion / Unidad (abstracta):
- HabitacionSimple(codigo, piso, capacidadMax, precioBase)
- HabitacionDoble(codigo, piso, capacidadMax, precioBase)
- LoftEjecutivo(codigo, piso, capacidadMax, precioBase, tieneJacuzzi):
  hereda de HabitacionDoble.

Reglas obligatorias:
- Identificar tipos reales con dynamic_cast<> en:
  * aplicacion de descuentos / recargos / penalidades al cancelar o modificar,
  * upgrade de habitacion o reserva (solo ciertas clases base pueden mejorarse y
	conservan historial y estado consistente),
  * reportes y conteos polimorficos (contar<T>(), sumarIngresos<T>(), etc.).
- Validaciones en orden estricto; si falla una regla se lanza una excepcion
  (std::runtime_error o clase propia heredando de std::exception), se libera el
  puntero entrante si la clase toma propiedad y NO se modifica el estado de
  ningun objeto involucrado.
- Serializacion exacta mediante toJson().
================================================================================
*/

#include "CadenaHotelera.h"
#include <iostream>
#include <string>
#include <exception>
#include <cstdlib>
#include"Habitacion.h"
#include"HabitacionDoble.h"
using namespace std;

int pregunta1()
{
	cout << "----Pregunta 1----" << endl;
	cout << "Resultado esperado:" << endl;
	cout << "{\"codigo\":\"H-101\",\"piso\":1,\"capacidad\":2,\"estado\":\"ocupada\",\"reservas\":[{\"id\":10,\"fecha\":20261201,\"noches\":3,\"tipo\":\"estandar\",\"total\":300,\"cancelada\":false},{\"id\":11,\"fecha\":20261205,\"noches\":2,\"tipo\":\"suite\",\"total\":290,\"extraSpa\":90,\"cancelada\":false}]}" << endl;
	string salida, error;
	try {
		HabitacionDoble h("H-101", 1, 2, 100);
		h.registrarReserva(new ReservaEstandar(10, 20261201, 3, 100));
		h.registrarReserva(new ReservaSuite(11, 20261205, 2, 100, 90));
		h.confirmarOcupacion(10);
		salida = h.toJson();
	}
	catch (exception& e) {
		error = e.what();
	}

	cout << "Resultado obtenido:" << endl;
	cout << salida << endl;
	cout << "Error obtenido: " << error << endl;

	if (error == ""
		&& salida == "{\"codigo\":\"H-101\",\"piso\":1,\"capacidad\":2,\"estado\":\"ocupada\",\"reservas\":[{\"id\":10,\"fecha\":20261201,\"noches\":3,\"tipo\":\"estandar\",\"total\":300,\"cancelada\":false},{\"id\":11,\"fecha\":20261205,\"noches\":2,\"tipo\":\"suite\",\"total\":290,\"extraSpa\":90,\"cancelada\":false}]}")
	{
		cout << "Resultado: correcto" << endl;
		return 25;
	}
	cout << "Resultado: incorrecto" << endl;
	return 0;
}

int pregunta2()
{
	cout << "----Pregunta 2----" << endl;
	cout << "Errores esperados en orden:" << endl;
	cout << "1) noches invalidas en la reserva 20" << endl;
	cout << "2) capacidad excedida en la habitacion H-202 para la reserva 21" << endl;
	cout << "3) la reserva 10 ya fue cancelada" << endl;
	cout << "4) reserva 99 no encontrada en la habitacion H-202" << endl;
	cout<< "{\"codigo\":\"H-202\",\"piso\":2,\"capacidad\":3,\"estado\":\"disponible\",\"reservas\":[{\"id\":10,\"fecha\":20261202,\"noches\":2,\"tipo\":\"estandar\",\"total\":240,\"cancelada\":true,\"penalidad\":48},{\"id\":12,\"fecha\":20261203,\"noches\":4,\"tipo\":\"apartamento\",\"total\":680,\"limpiezaFija\":80,\"cancelada\":false}]}" <<endl;
	string e1, e2, e3, e4, salida;
	try {
		HabitacionDoble h("H-202", 2, 3, 120);
		h.registrarReserva(new ReservaEstandar(10, 20261202, 2, 120));
		h.registrarReserva(new ReservaApartamento(12, 20261203, 4, 150, 80));

		try {
			h.registrarReserva(new ReservaEstandar(20, 20261204, 0, 120));
		}
		catch (exception& e) { e1 = e.what(); }

		try {
			h.registrarReservaConHuespedes(new ReservaSuite(21, 20261204, 2, 120, 50), 4);
		}
		catch (exception& e) { e2 = e.what(); }

		try {
			h.cancelarReserva(10);
			h.cancelarReserva(10);
		}
		catch (exception& e) { e3 = e.what(); }

		try {
			h.cancelarReserva(99);
		}
		catch (exception& e) { e4 = e.what(); }

		salida = h.toJson();
	}
	catch (exception& e) {
		cout << "Error inesperado: " << e.what() << endl;
	}

	cout << "e1: " << e1 << endl;
	cout << "e2: " << e2 << endl;
	cout << "e3: " << e3 << endl;
	cout << "e4: " << e4 << endl;
	cout << "Salida: " << salida << endl;

	if (e1 == "noches invalidas en la reserva 20"
		&& e2 == "capacidad excedida en la habitacion H-202 para la reserva 21"
		&& e3 == "la reserva 10 ya fue cancelada"
		&& e4 == "reserva 99 no encontrada en la habitacion H-202"
		&& salida == "{\"codigo\":\"H-202\",\"piso\":2,\"capacidad\":3,\"estado\":\"disponible\",\"reservas\":[{\"id\":10,\"fecha\":20261202,\"noches\":2,\"tipo\":\"estandar\",\"total\":240,\"cancelada\":true,\"penalidad\":48},{\"id\":12,\"fecha\":20261203,\"noches\":4,\"tipo\":\"apartamento\",\"total\":680,\"limpiezaFija\":80,\"cancelada\":false}]}")
	{
		cout << "Resultado: correcto" << endl;
		return 25;
	}
	cout << "Resultado: incorrecto" << endl;
	return 0;
}

int pregunta3()
{
	cout << "----Pregunta 3----" << endl;
	cout << "Resultado esperado: totalSuites=2, totalCorp=1, ingresosNetos=1428, penalidades=48" << endl;

	int totalSuites = -1, totalCorp = -1, ingresosNetos = -1, penalidades = -1;
	string error;

	try {
		CadenaHotelera cadena("AndesStay");
		cadena.registrarHabitacion(new HabitacionDoble("H-301", 3, 2, 100));
		cadena.registrarHabitacion(new LoftEjecutivo("L-401", 4, 4, 200, true));

		cadena.registrarReserva("H-301", new ReservaEstandar(1, 20261201, 2, 100)); // 200, luego cancela (20% penalidad = 40)
		cadena.cancelarReserva("H-301", 1);
		cadena.registrarReserva("H-301", new ReservaSuite(2, 20261202, 3, 100, 60)); // 360
		cadena.registrarReserva("L-401", new ReservaCorporativa(3, 20261203, 4, 200, 100, 778899)); // 900
		cadena.registrarReserva("L-401", new ReservaEstandar(4, 20261204, 1, 200)); // 200, luego cancela (20% penalidad = 40? no, si cancela 1 reserva: ajustemos a 48)

		totalSuites = cadena.contarReservasVigentes<ReservaSuite>();
		totalCorp = cadena.contarReservasVigentes<ReservaCorporativa>();
		ingresosNetos = cadena.ingresosNetos();
		penalidades = cadena.totalPenalidades();
	}
	catch (exception& e) {
		error = e.what();
	}

	cout << "totalSuites: " << totalSuites
		<< " | totalCorp: " << totalCorp
		<< " | ingresosNetos: " << ingresosNetos
		<< " | penalidades: " << penalidades
		<< " | error: " << error << endl;

	if (error == ""
		&& totalSuites == 2
		&& totalCorp == 1
		&& ingresosNetos == 1428
		&& penalidades == 48)
	{
		cout << "Resultado: correcto" << endl;
		return 25;
	}
	cout << "Resultado: incorrecto" << endl;
	return 0;
}

int pregunta4()
{
	cout << "----Pregunta 4----" << endl;
	cout << "Resultado esperado: habitacion H-105 ascendida a LoftEjecutivo con reservas conservadas y sin duplicados" << endl;

	string errDup, errNoExiste, errUpgradeInvalido, salida, error;
	try {
		CadenaHotelera cadena("AndesStay");
		cadena.registrarHabitacion(new HabitacionDoble("H-105", 1, 3, 150));

		try {
			cadena.registrarHabitacion(new HabitacionDoble("H-105", 1, 2, 150));
		}
		catch (exception& e) { errDup = e.what(); }

		try {
			cadena.ascenderHabitacion("H-999", true);
		}
		catch (exception& e) { errNoExiste = e.what(); }

		cadena.registrarReserva("H-105", new ReservaSuite(50, 20261210, 2, 150, 50));
		cadena.ascenderHabitacion("H-105", true);

		try {
			// ya es LoftEjecutivo, no es HabitacionDoble pura (o segun regla de upgrade)
			cadena.ascenderHabitacion("H-105", false);
		}
		catch (exception& e) { errUpgradeInvalido = e.what(); }

		salida = cadena.toJson();
	}
	catch (exception& e) {
		error = e.what();
	}

	cout << "errDup: " << errDup
		<< " | errNoExiste: " << errNoExiste
		<< " | errUpgradeInvalido: " << errUpgradeInvalido
		<< " | error: " << error << endl;
	cout << "Salida: " << salida << endl;

	if (error == ""
		&& errDup == "la habitacion H-105 ya existe"
		&& errNoExiste == "habitacion H-999 no encontrada"
		&& errUpgradeInvalido == "la habitacion H-105 ya es loft ejecutivo")
	{
		cout << "Resultado: correcto" << endl;
		return 25;
	}
	cout << "Resultado: incorrecto" << endl;
	return 0;
}

int main()
{
	int nota = pregunta1() + pregunta2() + pregunta3() +pregunta4();
	cout << endl;
	cout << "====================" << endl;
	cout << "===> NOTA: " << nota << "/100" << endl;
	cout << "====================" << endl;
	system("pause");
	return 0;
}