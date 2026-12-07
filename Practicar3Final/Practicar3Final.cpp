/*
Un taller tecnico desea administrar sus equipos y ordenes de reparacion.
- Usar Lista<T> para almacenar equipos, clientes y ordenes activas. Mantener orden de registro.
- EquipoLaptop(codigo,modelo) y EquipoServidor(codigo,modelo) derivan de Equipo.
  Todos comienzan disponibles; operator+= registra equipos por codigo unico.
- ClienteParticular(nombre) y ClienteEmpresa(nombre) derivan de Cliente.

  registrarCliente(cliente) registra por nombre unico ("cliente <nombre> ya registrado").
- asignar(nombre,codigo,horas) valida en este orden: cliente existente, equipo existente,
  disponible, permiso, horas. 
  Particulares solo pueden asignar laptops (1 a 5 horas);
  empresas pueden asignar laptops (1 a 10 horas); 
  servidores solo empresas por 2 horas.


  Errores: "cliente <nombre> no encontrado", "equipo <codigo> no encontrado",
  "equipo <codigo> no disponible", "<nombre> no puede reparar servidores",
  "horas invalidas para el equipo <codigo>". Duplicado: "equipo <codigo> ya registrado".
- Una asignacion exitosa marca el equipo no disponible y registra codigo y horas.
- finalizar(nombre,codigo) retira la orden activa de ese cliente y libera el equipo.
  Si el cliente existe pero no posee esa orden: "<nombre> no tiene el equipo <codigo>".
  Un error no cambia el estado. Las ordenes no son propietarias de los equipos.
- Reportes contar<T>() sobre equipos (dynamic_cast), ordenesActivas(), equiposDisponibles().
- El JSON contiene solo ordenes activas y conserva el orden indicado.
*/
#include <iostream>
#include <string>
#include <exception>
#include <cstdlib>
#include "Taller.h"
using namespace std;

int pregunta1()
{
    cout << "----Pregunta 1----" << endl;
    cout<< "{\"nombre\":\"TecnoFix\",\"equipos\":[{\"codigo\":\"E1\",\"modelo\":\"ThinkPad\",\"tipo\":\"laptop\",\"disponible\":true},{\"codigo\":\"E2\",\"modelo\":\"RackPro\",\"tipo\":\"servidor\",\"disponible\":true},{\"codigo\":\"E3\",\"modelo\":\"MacBook\",\"tipo\":\"laptop\",\"disponible\":true}],\"clientes\":[]}" <<endl;
    string error1;
    Taller t("TecnoFix");
    try {
        t += new EquipoLaptop("E1", "ThinkPad");
        t += new EquipoServidor("E2", "RackPro");
        t += new EquipoLaptop("E3", "MacBook");
        t += new EquipoLaptop("E1", "Otro");
    }
    catch (exception& e) {
        error1 = e.what();
    }
    string result = t.toJson();
    cout << result << endl;
    cout << error1 << endl;
    if (error1 == "equipo E1 ya registrado"
        && result == "{\"nombre\":\"TecnoFix\",\"equipos\":[{\"codigo\":\"E1\",\"modelo\":\"ThinkPad\",\"tipo\":\"laptop\",\"disponible\":true},{\"codigo\":\"E2\",\"modelo\":\"RackPro\",\"tipo\":\"servidor\",\"disponible\":true},{\"codigo\":\"E3\",\"modelo\":\"MacBook\",\"tipo\":\"laptop\",\"disponible\":true}],\"clientes\":[]}")
    {
        cout << "Resultado: correcto" << endl;
        return 20;
    }
    cout << "Resultado: incorrecto" << endl;
    return 0;
}

int pregunta2()
{
    cout << "----Pregunta 2----" << endl;
    cout<< "{\"nombre\":\"TecnoFix\",\"equipos\":[{\"codigo\":\"E1\",\"modelo\":\"ThinkPad\",\"tipo\":\"laptop\",\"disponible\":false},{\"codigo\":\"E2\",\"modelo\":\"RackPro\",\"tipo\":\"servidor\",\"disponible\":false},{\"codigo\":\"E3\",\"modelo\":\"MacBook\",\"tipo\":\"laptop\",\"disponible\":true}],\"clientes\":[{\"nombre\":\"ana\",\"tipo\":\"particular\",\"ordenes\":[{\"codigo\":\"E1\",\"horas\":5}]},{\"nombre\":\"luis\",\"tipo\":\"empresa\",\"ordenes\":[{\"codigo\":\"E2\",\"horas\":2}]}]}" <<endl;
    string error1;
    Taller t("TecnoFix");
    try {
        t += new EquipoLaptop("E1", "ThinkPad");
        t += new EquipoServidor("E2", "RackPro");
        t += new EquipoLaptop("E3", "MacBook");
        t.registrarCliente(new ClienteParticular("ana"));
        t.registrarCliente(new ClienteEmpresa("luis"));
        t.asignar("ana", "E1", 5);
        t.asignar("luis", "E2", 2);
    }
    catch (exception& e) {
        error1 = e.what();
    }
    string result = t.toJson();
    cout << result << endl;
    cout << error1 << endl;
    if (error1 == ""
        && result == "{\"nombre\":\"TecnoFix\",\"equipos\":[{\"codigo\":\"E1\",\"modelo\":\"ThinkPad\",\"tipo\":\"laptop\",\"disponible\":false},{\"codigo\":\"E2\",\"modelo\":\"RackPro\",\"tipo\":\"servidor\",\"disponible\":false},{\"codigo\":\"E3\",\"modelo\":\"MacBook\",\"tipo\":\"laptop\",\"disponible\":true}],\"clientes\":[{\"nombre\":\"ana\",\"tipo\":\"particular\",\"ordenes\":[{\"codigo\":\"E1\",\"horas\":5}]},{\"nombre\":\"luis\",\"tipo\":\"empresa\",\"ordenes\":[{\"codigo\":\"E2\",\"horas\":2}]}]}")
    {
        cout << "Resultado: correcto" << endl;
        return 20;
    }
    cout << "Resultado: incorrecto" << endl;
    return 0;
}

int pregunta3()
{
    cout << "----Pregunta 3----" << endl;
    string error1, error2, error3;
    Taller t("TecnoFix");
    try {
        t += new EquipoLaptop("E1", "ThinkPad");
        t += new EquipoServidor("E2", "RackPro");
        t += new EquipoLaptop("E3", "MacBook");
        t.registrarCliente(new ClienteParticular("ana"));
        t.registrarCliente(new ClienteEmpresa("luis"));
        t.asignar("ana", "E2", 2);
    }
    catch (exception& e) {
        error1 = e.what();
    }
    try {
        t.asignar("ana", "E1", 6);
    }
    catch (exception& e) {
        error2 = e.what();
    }
    try {
        t.asignar("ana", "E1", 5);
        t.asignar("luis", "E1", 2);
    }
    catch (exception& e) {
        error3 = e.what();
    }
    string result = t.toJson();
    cout << result << endl;
    cout << error1 << endl;
    cout << error2 << endl;
    cout << error3 << endl;
    if (error1 == "ana no puede reparar servidores"
        && error2 == "horas invalidas para el equipo E1"
        && error3 == "equipo E1 no disponible"
        && result == "{\"nombre\":\"TecnoFix\",\"equipos\":[{\"codigo\":\"E1\",\"modelo\":\"ThinkPad\",\"tipo\":\"laptop\",\"disponible\":false},{\"codigo\":\"E2\",\"modelo\":\"RackPro\",\"tipo\":\"servidor\",\"disponible\":true},{\"codigo\":\"E3\",\"modelo\":\"MacBook\",\"tipo\":\"laptop\",\"disponible\":true}],\"clientes\":[{\"nombre\":\"ana\",\"tipo\":\"particular\",\"ordenes\":[{\"codigo\":\"E1\",\"horas\":5}]},{\"nombre\":\"luis\",\"tipo\":\"empresa\",\"ordenes\":[]}]}")
    {
        cout << "Resultado: correcto" << endl;
        return 20;
    }
    cout << "Resultado: incorrecto" << endl;
    return 0;
}

int pregunta4()
{
    cout << "----Pregunta 4----" << endl;
    string error1, error2;
    Taller t("TecnoFix");
    try {
        t += new EquipoLaptop("E1", "ThinkPad");
        t += new EquipoServidor("E2", "RackPro");
        t += new EquipoLaptop("E3", "MacBook");
        t.registrarCliente(new ClienteParticular("ana"));
        t.registrarCliente(new ClienteEmpresa("luis"));
        t.asignar("ana", "E1", 3);
        t.asignar("ana", "E3", 4);
        t.finalizar("ana", "E1");
        t.asignar("luis", "E1", 8);
    }
    catch (exception& e) {
        error1 = e.what();
    }
    try {
        t.finalizar("ana", "E1");
    }
    catch (exception& e) {
        error2 = e.what();
    }
    string result = t.toJson();
    cout << result << endl;
    cout << error1 << endl;
    cout << error2 << endl;
    if (error1 == ""
        && error2 == "ana no tiene el equipo E1"
        && result == "{\"nombre\":\"TecnoFix\",\"equipos\":[{\"codigo\":\"E1\",\"modelo\":\"ThinkPad\",\"tipo\":\"laptop\",\"disponible\":false},{\"codigo\":\"E2\",\"modelo\":\"RackPro\",\"tipo\":\"servidor\",\"disponible\":true},{\"codigo\":\"E3\",\"modelo\":\"MacBook\",\"tipo\":\"laptop\",\"disponible\":false}],\"clientes\":[{\"nombre\":\"ana\",\"tipo\":\"particular\",\"ordenes\":[{\"codigo\":\"E3\",\"horas\":4}]},{\"nombre\":\"luis\",\"tipo\":\"empresa\",\"ordenes\":[{\"codigo\":\"E1\",\"horas\":8}]}]}")
    {
        cout << "Resultado: correcto" << endl;
        return 20;
    }
    cout << "Resultado: incorrecto" << endl;
    return 0;
}

int pregunta5()
{
    cout << "----Pregunta 5----" << endl;
    string error1;
    Taller t("TecnoFix");
    int laptops = -1, servidores = -1, activas = -1, disponibles = -1;
    try {
        t += new EquipoLaptop("E1", "ThinkPad");
        t += new EquipoServidor("E2", "RackPro");
        t += new EquipoLaptop("E3", "MacBook");
        t.registrarCliente(new ClienteParticular("ana"));
        t.registrarCliente(new ClienteEmpresa("luis"));
        t.asignar("luis", "E2", 2);
        t.asignar("ana", "E3", 2);
        laptops = t.contar<EquipoLaptop>();
        servidores = t.contar<EquipoServidor>();
        activas = t.ordenesActivas();
        disponibles = t.equiposDisponibles();
    }
    catch (exception& e) {
        error1 = e.what();
    }
    string result = t.toJson();
    cout << result << endl;
    cout << error1 << endl;
    if (error1 == ""
        && result == "{\"nombre\":\"TecnoFix\",\"equipos\":[{\"codigo\":\"E1\",\"modelo\":\"ThinkPad\",\"tipo\":\"laptop\",\"disponible\":true},{\"codigo\":\"E2\",\"modelo\":\"RackPro\",\"tipo\":\"servidor\",\"disponible\":false},{\"codigo\":\"E3\",\"modelo\":\"MacBook\",\"tipo\":\"laptop\",\"disponible\":false}],\"clientes\":[{\"nombre\":\"ana\",\"tipo\":\"particular\",\"ordenes\":[{\"codigo\":\"E3\",\"horas\":2}]},{\"nombre\":\"luis\",\"tipo\":\"empresa\",\"ordenes\":[{\"codigo\":\"E2\",\"horas\":2}]}]}"
        && laptops == 2 && servidores == 1 && activas == 2 && disponibles == 1)
    {
        cout << "Resultado: correcto" << endl;
        return 20;
    }
    cout << "Resultado: incorrecto" << endl;
    return 0;
}

int main()
{
    int nota = pregunta1() + pregunta2() + pregunta3() + pregunta4() +pregunta5();
    cout << endl;
    cout << "====================" << endl;
    cout << "===> NOTA: " << nota << "/100" << endl;
    cout << "====================" << endl;
    system("pause");
    return 0;
}