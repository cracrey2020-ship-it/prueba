#include <stdio.h>
#include <string.h>
#include "boletos.h"

int main(void) {
    int opcion;

    do {
        printf("\n--- VENTA DE BOLETOS ---\n");
        printf("1. Comprar boleto\n");
        printf("2. Mostrar asientos y ventas\n");
        printf("3. Buscar venta por asiento\n");
        printf("4. Resumen de cobros y asientos vendidos\n");
        printf("5. Cambiar estado de un asiento\n");
        printf("6. Salir\n");
        printf("Seleccione una opcion: ");
        opcion = validarEnteroRango(1, 6);

        switch (opcion) {
            case 1:
                compraVoltetos();
                break;
            case 2:
                mostrar();
                break;
            case 3:
                buscar();
                break;
            case 4:
                resumenVentas();
                break;
            case 5:
                cambiarEstadoAsiento();
                break;
            case 6:
                printf("Hasta pronto.\n");
                break;
        }
    } while (opcion != 6);

    return 0;
}

