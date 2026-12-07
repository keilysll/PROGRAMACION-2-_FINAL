/*
================================================================================
EXAMEN FINAL - PROGRAMACION 2
================================================================================
Contexto general:
Se evaluan 4 preguntas sobre un sistema de gestion de proyectos y tareas en C++
(herencia, polimorfismo con dynamic_cast<>, colecciones ordenadas, manejo de
excepciones y serializacion JSON).

Reglas principales:
- Jerarquia de Tarea (abstracta): TareaSimple, TareaCompuesta, TareaUrgente
  (hereda de TareaUrgente o TareaCompuesta).
- Identificar tipos reales unicamente con dynamic_cast<> (sin enums ni strings
  para ramificar logica).
- Lanzar excepciones (std::runtime_error o clase propia heredando de
  std::exception) ante datos invalidos, duplicados, limites o estados
  inconsistentes, sin dejar cambios parciales cuando falle una operacion.
- Serializacion mediante toJson().
================================================================================
*/

#include "GestorProyectos.h"
#include <iostream>
#include <string>
#include <exception>
#include <cstdlib>
#include"Proyecto.h"
using namespace std;

int pregunta1()
{
	cout << "----Pregunta 1----" << endl;
	cout << "Resultado esperado:" << endl;
	cout << "{\"codigo\":\"PRJ-1\",\"titulo\":\"Backend API\",\"tareas\":[{\"id\":1,\"titulo\":\"Diseno BD\",\"tipo\":\"simple\",\"horas\":6,\"completada\":false},{\"id\":2,\"titulo\":\"Auth JWT\",\"tipo\":\"urgente\",\"horas\":8,\"prioridad\":1,\"completada\":false}]}" << endl;
	string error;
	string salida;
	try {
		Proyecto p("PRJ-1", "Backend API");
		p.agregarTarea(new TareaSimple(1, "Diseno BD", 6));
		p.agregarTarea(new TareaUrgente(2, "Auth JWT", 8, 1));
		salida = p.toJson();
	}
	catch (exception& e) {
		error = e.what();
	}

	cout << "Resultado obtenido:" << endl;
	cout << salida << endl;
	cout << "Error obtenido: " << error << endl;

	if (error == ""
		&& salida == "{\"codigo\":\"PRJ-1\",\"titulo\":\"Backend API\",\"tareas\":[{\"id\":1,\"titulo\":\"Diseno BD\",\"tipo\":\"simple\",\"horas\":6,\"completada\":false},{\"id\":2,\"titulo\":\"Auth JWT\",\"tipo\":\"urgente\",\"horas\":8,\"prioridad\":1,\"completada\":false}]}")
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
	cout << "Error esperado: horas invalidas en la tarea 3" << endl;

	string error1, error2, error3;
	try {
		Proyecto p("PRJ-2", "Frontend Web");
		p.agregarTarea(new TareaSimple(1, "Maquetado", 5));
		// id duplicado debe lanzar excepcion
		try {
			p.agregarTarea(new TareaSimple(1, "Duplicada", 4));
		}
		catch (exception& e) {
			error1 = e.what();
		}
		// horas <= 0 debe lanzar excepcion
		try {
			p.agregarTarea(new TareaSimple(3, "Sin horas", 0));
		}
		catch (exception& e) {
			error2 = e.what();
		}
		// completar tarea inexistente debe lanzar excepcion
		try {
			p.completarTarea(99);
		}
		catch (exception& e) {
			error3 = e.what();
		}
	}
	catch (exception& e) {
		cout << "Error inesperado: " << e.what() << endl;
	}

	cout << "Errores: [" << error1 << "] [" << error2 << "] [" << error3 << "]" << endl;

	if (error1 == "la tarea 1 ya existe"
		&& error2 == "horas invalidas en la tarea 3"
		&& error3 == "tarea 99 no encontrada")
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
	cout << "Resultado esperado: horasUrgentes=14, totalCompuestas=2" << endl;

	int horasUrgentes = -1;
	int totalCompuestas = -1;
	string error;

	try {
		Proyecto p("PRJ-3", "Movil App");
		p.agregarTarea(new TareaSimple(1, "Setup", 4));
		p.agregarTarea(new TareaUrgente(2, "Crash login", 6, 1));
		p.agregarTarea(new TareaUrgente(3, "Pago QR", 8, 2));
		p.agregarTarea(new TareaCompuesta(4, "Checkout", 12));
		p.agregarTarea(new TareaCriticaCompuesta(5, "Seguridad", 10, 1));

		// usar dynamic_cast<> para sumar horas de tareas urgentes y contar tareas compuestas
		horasUrgentes = p.horasPorTipo<TareaUrgente>();
		totalCompuestas = p.contarTareas<TareaCompuesta>();
	}
	catch (exception& e) {
		error = e.what();
	}

	cout << "horasUrgentes: " << horasUrgentes
		<< " | totalCompuestas: " << totalCompuestas
		<< " | error: " << error << endl;

	if (error == "" && horasUrgentes == 14 && totalCompuestas == 2)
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
	cout << "Resultado esperado:" << endl;
	cout << "{\"nombre\":\"StudioDev\",\"proyectos\":[{\"codigo\":\"PRJ-A\",\"titulo\":\"Core\",\"tareas\":[{\"id\":1,\"titulo\":\"Motor\",\"tipo\":\"simple\",\"horas\":10,\"completada\":true}]},{\"codigo\":\"PRJ-B\",\"titulo\":\"Portal\",\"tareas\":[{\"id\":2,\"titulo\":\"Reportes\",\"tipo\":\"urgente\",\"horas\":5,\"prioridad\":2,\"completada\":false}]}]}" << endl;

	string salida, error;
	try {
		GestorProyectos gestor("StudioDev");
		// se registran desordenados y el gestor los ordena por codigo
		gestor.registrarProyecto(new Proyecto("PRJ-B", "Portal"));
		gestor.registrarProyecto(new Proyecto("PRJ-A", "Core"));

		gestor.agregarTarea("PRJ-A", new TareaSimple(1, "Motor", 10));
		gestor.completarTarea("PRJ-A", 1);
		gestor.agregarTarea("PRJ-B", new TareaUrgente(2, "Reportes", 5, 2));

		salida = gestor.toJson();
	}
	catch (exception& e) {
		error = e.what();
	}

	cout << "Resultado obtenido:" << endl;
	cout << salida << endl;
	cout << "Error obtenido: " << error << endl;

	if (error == ""
		&& salida == "{\"nombre\":\"StudioDev\",\"proyectos\":[{\"codigo\":\"PRJ-A\",\"titulo\":\"Core\",\"tareas\":[{\"id\":1,\"titulo\":\"Motor\",\"tipo\":\"simple\",\"horas\":10,\"completada\":true}]},{\"codigo\":\"PRJ-B\",\"titulo\":\"Portal\",\"tareas\":[{\"id\":2,\"titulo\":\"Reportes\",\"tipo\":\"urgente\",\"horas\":5,\"prioridad\":2,\"completada\":false}]}]}")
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