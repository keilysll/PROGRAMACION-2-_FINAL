/*
Una empresa telefonica desea un sistema para el control de paquetes de SMS e internet que ofrece
a sus clientes, se debe considerar las siguientes funcionalidades:
- Registrar usuarios.
- Registrar envio de SMS.
- Registrar uso de megas.
- Registrar cobros sobre los paquetes y el saldo principal.
Nota:
- Costo de SMS: 2 Bs.
- Costo de mega: 1 Bs.
*/
//#include "Empresa.h"
#include"Telefonica.h"
#include "Usuario.h"
//Crear Telefonica(nombre, direccion)
Telefonica tigo("tigo", "Santa Cruz");

int pregunta1()
{
    cout << "----Pregunta 1----" << endl;
    cout<< "{\"nombre\":\"maria\",\"saldo\":10,\"paquetes\":[{\"tipo\":\"sms\",\"saldo sms\":2},{\"tipo\":\"megas\",\"saldo megas\":0}],\"detalle\":[{\"id\":1,\"fecha\":20220201,\"destinatario\":\"pedro\",\"tipo\":\"sms\"},{\"id\":2,\"fecha\":20220201,\"destinatario\":\"luis\",\"tipo\":\"sms\"},{\"id\":3,\"fecha\":20220201,\"tipo\":\"descarga\"},{\"id\":4,\"fecha\":20220201,\"tipo\":\"descarga\"},{\"id\":5,\"fecha\":20220201,\"tipo\":\"descarga\"},{\"id\":6,\"fecha\":20220201,\"tipo\":\"descarga\"},{\"id\":7,\"fecha\":20220201,\"tipo\":\"descarga\"}]}" <<endl;
    string error;
    // Crear usuario(nombre, saldo Bs)
    Usuario usuario("maria", 10);
    try {
        // Registrar paquetes
        usuario.getPaquetes().registrar(new PaqueteSMS(4));    // 4 SMS incluidos
        usuario.getPaquetes().registrar(new PaqueteMegas(10)); // 10 megas incluidos
        // Enviar SMS(id, fecha, destinatario)
        usuario.ejecutarAccion(new SMS(1, 20220201, "pedro"));
        usuario.ejecutarAccion(new SMS(2, 20220201, "luis"));
        // Registrar uso de megas(id, megas, fecha)
        usuario.ejecutarAccion(new Descarga(3, 3, 20220201));
        usuario.ejecutarAccion(new Descarga(4, 3, 20220201));
        usuario.ejecutarAccion(new Descarga(5, 2, 20220201));
        usuario.ejecutarAccion(new Descarga(6, 1, 20220201));
        usuario.ejecutarAccion(new Descarga(7, 1, 20220201));
    }
    catch (exception& e) {
        error = e.what();
    }
    string result = usuario.toJson();
    cout << result << endl;
    cout << error << endl;
    if (error == "" && result == "{\"nombre\":\"maria\",\"saldo\":10,\"paquetes\":[{\"tipo\":\"sms\",\"saldo sms\":2},{\"tipo\":\"megas\",\"saldo megas\":0}],\"detalle\":[{\"id\":1,\"fecha\":20220201,\"destinatario\":\"pedro\",\"tipo\":\"sms\"},{\"id\":2,\"fecha\":20220201,\"destinatario\":\"luis\",\"tipo\":\"sms\"},{\"id\":3,\"fecha\":20220201,\"tipo\":\"descarga\"},{\"id\":4,\"fecha\":20220201,\"tipo\":\"descarga\"},{\"id\":5,\"fecha\":20220201,\"tipo\":\"descarga\"},{\"id\":6,\"fecha\":20220201,\"tipo\":\"descarga\"},{\"id\":7,\"fecha\":20220201,\"tipo\":\"descarga\"}]}")
    {
        cout << "Resultado: correcto" << endl;
        return 40;
    }
    cout << "Resultado: incorrecto" << endl;
    return 0;
}

int pregunta2()
{
    cout << "----Pregunta 2----" << endl;
    string error;
    // Crear usuario(nombre, saldo)
    Usuario usuario("maria", 0);
    try {
        // Registrar paquetes
        usuario.getPaquetes().registrar(new PaqueteSMS(3));
        // Enviar SMS(id, fecha, destinatario)
        usuario.ejecutarAccion(new SMS(1, 20220201, "pedro"));
        usuario.ejecutarAccion(new SMS(2, 20220201, "luis"));
        usuario.ejecutarAccion(new SMS(3, 20220201, "ana"));
        usuario.ejecutarAccion(new SMS(4, 20220201, "jose")); // sin saldo en paquete ni principal
        usuario.ejecutarAccion(new SMS(5, 20220201, "rosa"));
    }
    catch (exception& e) {
        error = e.what();
    }
    string result = usuario.toJson();
    cout << result << endl;
    cout << error << endl;
    if (error == "saldo insuficiente maria no pudo enviar sms 4" && result == "{\"nombre\":\"maria\",\"saldo\":0,\"paquetes\":[{\"tipo\":\"sms\",\"saldo sms\":0}],\"detalle\":[{\"id\":1,\"fecha\":20220201,\"destinatario\":\"pedro\",\"tipo\":\"sms\"},{\"id\":2,\"fecha\":20220201,\"destinatario\":\"luis\",\"tipo\":\"sms\"},{\"id\":3,\"fecha\":20220201,\"destinatario\":\"ana\",\"tipo\":\"sms\"}]}")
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
    string error;
    // Crear usuario(nombre, saldo)
    Usuario usuario("pedro", 2);
    try {
        // Registrar paquetes
        usuario.getPaquetes().registrar(new PaqueteSMS(2));
        // Enviar SMS(id, fecha, destinatario)
        usuario.ejecutarAccion(new SMS(1, 20220201, "ana"));
        usuario.ejecutarAccion(new SMS(2, 20220201, "luis"));
        usuario.ejecutarAccion(new SMS(3, 20220201, "jose")); // sin saldo en paquete, usa saldo principal (2 Bs)
        usuario.ejecutarAccion(new SMS(4, 20220201, "rosa")); // sin saldo principal
    }
    catch (exception& e) {
        error = e.what();
    }
    string result = usuario.toJson();
    cout << result << endl;
    cout << error << endl;
    if (error == "saldo insuficiente pedro no pudo enviar sms 4" && result == "{\"nombre\":\"pedro\",\"saldo\":0,\"paquetes\":[{\"tipo\":\"sms\",\"saldo sms\":0}],\"detalle\":[{\"id\":1,\"fecha\":20220201,\"destinatario\":\"ana\",\"tipo\":\"sms\"},{\"id\":2,\"fecha\":20220201,\"destinatario\":\"luis\",\"tipo\":\"sms\"},{\"id\":3,\"fecha\":20220201,\"destinatario\":\"jose\",\"tipo\":\"sms\"}]}")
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
    cout<< "{\"nombre\":\"tigo\",\"dirreccion\":\"Santa Cruz\",\"clientes\":[{\"nombre\":\"maria\",\"saldo\":0,\"paquetes\":[{\"tipo\":\"sms\",\"saldo sms\":1},{\"tipo\":\"megas\",\"saldo megas\":0}],\"detalle\":[{\"id\":1,\"fecha\":20220201,\"destinatario\":\"ana\",\"tipo\":\"sms\"},{\"id\":3,\"fecha\":20220201,\"tipo\":\"descarga\"},{\"id\":4,\"fecha\":20220201,\"tipo\":\"descarga\"}]},{\"nombre\":\"pedro\",\"saldo\":10,\"paquetes\":[{\"tipo\":\"sms\",\"saldo sms\":1},{\"tipo\":\"megas\",\"saldo megas\":10}],\"detalle\":[{\"id\":2,\"fecha\":20220201,\"destinatario\":\"luis\",\"tipo\":\"sms\"}]}]}" <<endl;
    string error;
    try {
        // Registrar usuarios
        tigo.registrarCliente("maria", 10);
        tigo.registrarCliente("pedro", 10);
        // Registrar paquetes
        tigo.registrarPaquete("maria", new PaqueteSMS(2));
        tigo.registrarPaquete("maria", new PaqueteMegas(10));
        tigo.registrarPaquete("pedro", new PaqueteSMS(2));
        tigo.registrarPaquete("pedro", new PaqueteMegas(10));
        // Enviar SMS(usuario, id, fecha, destinatario)
        tigo.registrarSMS("maria", 1, 20220201, "ana");
        tigo.registrarSMS("pedro", 2, 20220201, "luis");
        // Registrar uso de megas(usuario, id, fecha, megas)
        tigo.registrarDescarga("maria", 3, 20220201, 10);
        tigo.registrarDescarga("maria", 4, 20220201, 10);
    }
    catch (exception& e) {
        error = e.what();
    }
    string result = tigo.toJson();
    cout << result << endl;
    cout << error << endl;
    if (error == "" && result == "{\"nombre\":\"tigo\",\"dirreccion\":\"Santa Cruz\",\"clientes\":[{\"nombre\":\"maria\",\"saldo\":0,\"paquetes\":[{\"tipo\":\"sms\",\"saldo sms\":1},{\"tipo\":\"megas\",\"saldo megas\":0}],\"detalle\":[{\"id\":1,\"fecha\":20220201,\"destinatario\":\"ana\",\"tipo\":\"sms\"},{\"id\":3,\"fecha\":20220201,\"tipo\":\"descarga\"},{\"id\":4,\"fecha\":20220201,\"tipo\":\"descarga\"}]},{\"nombre\":\"pedro\",\"saldo\":10,\"paquetes\":[{\"tipo\":\"sms\",\"saldo sms\":1},{\"tipo\":\"megas\",\"saldo megas\":10}],\"detalle\":[{\"id\":2,\"fecha\":20220201,\"destinatario\":\"luis\",\"tipo\":\"sms\"}]}]}")
    {
        cout << "Resultado: correcto" << endl;
        return 20;
    }
    cout << "Resultado: incorrecto" << endl;
    return 0;
}

int main()
{
    int nota = pregunta1() +pregunta2() + pregunta3() +pregunta4();
    cout << endl;
    cout << "====================" << endl;
    cout << "===> NOTA: " << nota << "/100" << endl;
    cout << "====================" << endl;
    system("pause");
    return 0;
}