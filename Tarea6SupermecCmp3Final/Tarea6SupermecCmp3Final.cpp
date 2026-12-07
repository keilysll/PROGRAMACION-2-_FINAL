/*
Un supermercado desea un sistema informatico para administrar las ventas que realiza a sus clientes,
El sistema debe permitir realizar las siguientes operaciones:
- Registrar cajeros
- Registrar cajas
- Registrar ventas en las cajas
- Registrar productos en las ventas
- Obtener montos recaudados en las ventas.
*/

#include "Supermercado.h"
#include"Producto.h"
#include"Liquido.h"
#include"Solido.h"
#include"Lista.h"
#include"Caja.h"
int pregunta1()
{
	cout << "----Pregunta 1----" << endl;
	cout << "[{\"tipo\":\"liquido\",\"nombre\":\"leche\",\"precio\":5,\"mililitros\":1000},{\"tipo\":\"liquido\",\"nombre\":\"yogurt\",\"precio\":10,\"mililitros\":1000},{\"tipo\":\"solido\",\"nombre\":\"queso\",\"precio\":5,\"peso\":250}]" << endl;
	Lista<Producto> productos;
	//registrar producto liquido(nombre, precio, mililitros) en venta 0
	productos << new Liquido("leche", 5, 1000);
	productos << new Liquido("yogurt", 10, 1000);
	//registrar producto solido(nombre, precio, peso) en venta 0
	productos << new Solido("queso", 5, 250);
	cout << "Resultado obtenido:" << endl;
	//sumar los precios de los productos almacenados
	cout << productos.toJson(Producto::toJsonPtr) << endl;
	if (productos.toJson(Producto::toJsonPtr) == "[{\"tipo\":\"liquido\",\"nombre\":\"leche\",\"precio\":5,\"mililitros\":1000},{\"tipo\":\"liquido\",\"nombre\":\"yogurt\",\"precio\":10,\"mililitros\":1000},{\"tipo\":\"solido\",\"nombre\":\"queso\",\"precio\":5,\"peso\":250}]")
	{
		cout << "Resultado: correcto" << endl;
		return 30;
	}
	cout << "Resultado: incorrecto" << endl;
	return 0;
}

int pregunta2()
{
	cout << "----Pregunta 2----" << endl;
	cout << "Resultado esperado:" << endl;
	cout << "{\"numero\":1,\"cajero\":{\"nombre\":\"juan\",\"ci\":123},\"ventas\":[{\"nit\":\"12345\",\"items\":[{\"tipo\":\"liquido\",\"nombre\":\"leche\",\"precio\":5,\"mililitros\":1000},{\"tipo\":\"liquido\",\"nombre\":\"yogurt\",\"precio\":10,\"mililitros\":1000},{\"tipo\":\"solido\",\"nombre\":\"queso\",\"precio\":5,\"peso\":250}],\"monto total\":20,\"monto en efectivo\":200,\"cambio\":180},{\"nit\":\"12346\",\"items\":[{\"tipo\":\"solido\",\"nombre\":\"galleta\",\"precio\":8,\"peso\":100},{\"tipo\":\"solido\",\"nombre\":\"pan\",\"precio\":10,\"peso\":1000},{\"tipo\":\"solido\",\"nombre\":\"chocolate\",\"precio\":7,\"peso\":50}],\"monto total\":25,\"codigo de recibo\":\"asdf9876\"}]}" << endl;
	//crear cajero(nombre, ci)
	Cajero cajero("juan", 123);
	//crear caja(numero, cajero)
	Caja caja(1, &cajero);
	//registrar venta(nit, monto en efectivo pagado por el cliente) en caja
	caja << new EnEfectivo("12345", 200);
	//registrar producto liquido(nombre, precio, mililitros) en venta 0
	caja[0] << new Liquido("leche", 5, 1000);
	caja[0] << new Liquido("yogurt", 10, 1000);
	//registrar producto solido(nombre, precio, peso) en venta 0
	caja[0] << new Solido("queso", 5, 250);
	//registrar venta(nit, codigo de recibo de tarjeta) en caja
	caja << new ConTarjeta("12346", "asdf9876");
	//registrar productos en venta 1
	caja[1] << new Solido("galleta", 8, 100);
	caja[1] << new Solido("pan", 10, 1000);
	caja[1] << new Solido("chocolate", 7, 50);
	cout << "Resultado obtenido:" << endl;
	cout << caja.toJson() << endl;
	if (caja.toJson() == "{\"numero\":1,\"cajero\":{\"nombre\":\"juan\",\"ci\":123},\"ventas\":[{\"nit\":\"12345\",\"items\":[{\"tipo\":\"liquido\",\"nombre\":\"leche\",\"precio\":5,\"mililitros\":1000},{\"tipo\":\"liquido\",\"nombre\":\"yogurt\",\"precio\":10,\"mililitros\":1000},{\"tipo\":\"solido\",\"nombre\":\"queso\",\"precio\":5,\"peso\":250}],\"monto total\":20,\"monto en efectivo\":200,\"cambio\":180},{\"nit\":\"12346\",\"items\":[{\"tipo\":\"solido\",\"nombre\":\"galleta\",\"precio\":8,\"peso\":100},{\"tipo\":\"solido\",\"nombre\":\"pan\",\"precio\":10,\"peso\":1000},{\"tipo\":\"solido\",\"nombre\":\"chocolate\",\"precio\":7,\"peso\":50}],\"monto total\":25,\"codigo de recibo\":\"asdf9876\"}]}")
	{
		cout << "Resultado: correcto" << endl;
		return 30;
	}
	cout << "Resultado: incorrecto" << endl;
	return 0;
}

int pregunta3()
{
	cout << "----Pregunta 3----" << endl;
	cout << "Resultado esperado:" << endl;
	cout << "{\"nombre\":\"ic\",\"dirreccion\":\"america\",\"cajas\":[{\"numero\":1,\"cajero\":{\"nombre\":\"juan\",\"ci\":123},\"ventas\":[{\"nit\":\"12345\",\"items\":[{\"tipo\":\"liquido\",\"nombre\":\"yogurt\",\"precio\":10,\"mililitros\":1000},{\"tipo\":\"solido\",\"nombre\":\"queso\",\"precio\":5,\"peso\":250}],\"monto total\":15,\"codigo de recibo\":\"asdf9876\"}]},{\"numero\":2,\"cajero\":{\"nombre\":\"jose\",\"ci\":234},\"ventas\":[{\"nit\":\"12346\",\"items\":[{\"tipo\":\"liquido\",\"nombre\":\"leche\",\"precio\":5,\"mililitros\":1000},{\"tipo\":\"solido\",\"nombre\":\"chocolate\",\"precio\":7,\"peso\":50}],\"monto total\":12,\"monto en efectivo\":200,\"cambio\":188}]}],\"cajeros\":[{\"nombre\":\"juan\",\"ci\":123},{\"nombre\":\"jose\",\"ci\":234},{\"nombre\":\"pedro\",\"ci\":345}]}" << endl;
	//crear supermercado
	Supermercado supermercado("ic", "america");
	//registrar cajeros
	supermercado.getCajeros().registrar(new Cajero("juan", 123));
	supermercado.getCajeros().registrar(new Cajero("jose", 234));
	supermercado.getCajeros().registrar(new Cajero("pedro", 345));
	//registrar caja(numero caja, nombre cajero)
	supermercado.registrarCaja(1, "juan");
	supermercado.registrarCaja(2, "jose");
	//registrar venta en caja(numero caja, venta)
	supermercado.registrarVentaEnCaja(1, new ConTarjeta("12345", "asdf9876"));
	supermercado.registrarVentaEnCaja(2, new EnEfectivo("12346", 200));
	//registrar producto en venta(numero caja, nit, producto)
	supermercado.registrarProductoEnVenta(1, "12345", new Liquido("yogurt", 10, 1000));
	supermercado.registrarProductoEnVenta(1, "12345", new Solido("queso", 5, 250));
	supermercado.registrarProductoEnVenta(2, "12346", new Liquido("leche", 5, 1000));
	supermercado.registrarProductoEnVenta(2, "12346", new Solido("chocolate", 7, 50));

	cout << "Resultado obtenido:" << endl;
	cout << supermercado.toJson() << endl;
	if (supermercado.toJson() == "{\"nombre\":\"ic\",\"dirreccion\":\"america\",\"cajas\":[{\"numero\":1,\"cajero\":{\"nombre\":\"juan\",\"ci\":123},\"ventas\":[{\"nit\":\"12345\",\"items\":[{\"tipo\":\"liquido\",\"nombre\":\"yogurt\",\"precio\":10,\"mililitros\":1000},{\"tipo\":\"solido\",\"nombre\":\"queso\",\"precio\":5,\"peso\":250}],\"monto total\":15,\"codigo de recibo\":\"asdf9876\"}]},{\"numero\":2,\"cajero\":{\"nombre\":\"jose\",\"ci\":234},\"ventas\":[{\"nit\":\"12346\",\"items\":[{\"tipo\":\"liquido\",\"nombre\":\"leche\",\"precio\":5,\"mililitros\":1000},{\"tipo\":\"solido\",\"nombre\":\"chocolate\",\"precio\":7,\"peso\":50}],\"monto total\":12,\"monto en efectivo\":200,\"cambio\":188}]}],\"cajeros\":[{\"nombre\":\"juan\",\"ci\":123},{\"nombre\":\"jose\",\"ci\":234},{\"nombre\":\"pedro\",\"ci\":345}]}")
	{
		cout << "Resultado: correcto" << endl;
		return 40;
	}
	cout << "Resultado: incorrecto" << endl;
	return 0;
}

int main()
{
	int nota = pregunta1() + pregunta2() +pregunta3();
	cout << endl;
	cout << "====================" << endl;
	cout << "===> NOTA: " << nota << "/100" << endl;
	cout << "====================" << endl;
	system("pause");
	return 0;
}