
El sistema permite registrar la venta de boletos de autobús, consultar las ventas y controlar la disponibilidad de los 37 asientos.

2. Requisitos funcionales

1. Menú principal: mostrar opciones para comprar un boleto, listar asientos y ventas, buscar una venta, consultar el resumen de caja, cambiar el estado de un asiento y salir.
2. Registro de venta: solicitar número de asiento, cédula, edad, destino y si el pasajero es estudiante.
3. Selección de asiento: aceptar asientos numerados del 1 al 37 y evitar vender un asiento que ya esté vendido.
4. Selección de destino y tarifa base: ofrecer los siguientes destinos:
	- Riobamba: $6.00.
	- Ambato: $40.50.
	- Cuenca: $12.00.
5. **Descuentos:** aplicar 50% a pasajeros mayores de 60 años; de lo contrario, aplicar 30% si el pasajero es estudiante. Si no corresponde ninguna categoría, no aplicar descuento.
6. **Cálculo del pago:** calcular y mostrar el precio final de cada boleto después del descuento.
7. **Listado de asientos:** indicar cuáles están disponibles y cuáles vendidos. Para cada asiento vendido, mostrar destino, tarifa base, porcentaje y valor del descuento y precio final.
8. **Búsqueda:** permitir buscar por número de asiento. Si está vendido, mostrar destino, tipo de pasajero (adulto, estudiante o tercera edad) y total pagado; si está disponible, informar su estado.
9. **Resumen de caja:** mostrar el total cobrado, total devuelto, recaudación neta y cantidad de asientos vendidos actualmente.
10. **Cambio de estado:** permitir marcar un asiento disponible como vendido mediante el registro de sus datos de venta. Al cambiar un asiento vendido a disponible, registrar como devolución el importe que se pagó y liberar el asiento.
11. **Validación de entradas:** comprobar que asientos, edades, destinos, opciones del menú y respuestas de estudiante estén dentro de los rangos permitidos.

3. Reglas de negocio

- El sistema administra 37 asientos, identificados del 1 al 37.
- Cada asiento solo puede tener una venta activa a la vez.
- La edad de tercera edad tiene prioridad sobre la condición de estudiante: si un pasajero tiene más de 60 años, recibe el 50% aunque también sea estudiante.
- El precio final se calcula como tarifa base menos el valor del descuento.
- Al liberar un asiento vendido, se devuelve el precio final registrado para ese boleto.
- La recaudación neta se calcula como total cobrado menos total devuelto.

4. Requisitos no funcionales y alcance

- El programa debe compilar como aplicación de consola en C.
- Los mensajes y opciones se presentan en español y los importes se muestran con dos decimales.
- Los datos y acumulados se mantienen en memoria durante la ejecución; no se guardan en archivos ni en una base de datos. Al cerrar el programa, se pierden.
- El sistema registra ventas y destinos, pero no administra horarios de salida ni fechas de viaje.
