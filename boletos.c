#include <stdio.h>
#include <string.h>
#include "boletos.h"

struct bote persona[37];
static float totalCobrado = 0.0f;
static float totalDevuelto = 0.0f;

static const float ambato = 40.50f;
static const float riobamba = 6.0f;
static const float cuenca = 12.0f;

void limpiarBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void leerCadena(char *cadena, int tamaño) {
    if (fgets(cadena, tamaño, stdin) != NULL) {
        int len = (int)strlen(cadena);
        if (len > 0 && cadena[len - 1] == '\n') {
            cadena[len - 1] = '\0';
        } else {
            limpiarBuffer();
        }
    }
}

int validarEnteroRango(int minimo, int maximo) {
    int numero;
    int leidos;

    do {
        leidos = scanf("%d", &numero);
        limpiarBuffer();
        if (leidos != 1 || numero < minimo || numero > maximo) {
            printf("Error. Ingrese un numero entre %d y %d: ", minimo, maximo);
        }
    } while (leidos != 1 || numero < minimo || numero > maximo);

    return numero;
}

static void registrarVenta(int asiento) {
    int indice;
    int destino;
    int esEstudiante;
    float descuento = 0.0f;

    indice = asiento - 1;

    if (persona[indice].vendido) {
        printf("El asiento %d ya esta vendido.\n", asiento);
        return;
    }

    printf("Ingrese el numero de cedula: ");
    leerCadena(persona[indice].id, sizeof persona[indice].id);
    persona[indice].asiento = asiento;

    printf("Ingrese la edad: ");
    persona[indice].edad = validarEnteroRango(1, 120);

    printf("Seleccione el destino:\n1. RIOBAMBA\n2. AMBATO\n3. CUENCA\nOpcion: ");
    destino = validarEnteroRango(1, 3);
    persona[indice].destino = destino;

    switch (destino) {
        case 1:
            persona[indice].precioBase = riobamba;
            break;
        case 2:
            persona[indice].precioBase = ambato;
            break;
        default:
            persona[indice].precioBase = cuenca;
            break;
    }

    printf("Es estudiante? (1=Si, 0=No): ");
    esEstudiante = validarEnteroRango(0, 1);
    persona[indice].esEstudiante = esEstudiante;

    if (persona[indice].edad > 60) {
        persona[indice].porcentajeDescuento = 0.50f;
    } else if (esEstudiante) {
        persona[indice].porcentajeDescuento = 0.30f;
    } else {
        persona[indice].porcentajeDescuento = 0.0f;
    }

    descuento = persona[indice].precioBase * persona[indice].porcentajeDescuento;
    persona[indice].precio = persona[indice].precioBase - descuento;
    persona[indice].vendido = 1;
    totalCobrado += persona[indice].precio;

    printf("Asiento %d vendido correctamente.\n", asiento);
    printf("Precio final: $%.2f\n", persona[indice].precio);
}

void compraVoltetos(void) {
    int asiento;

    printf("Ingrese el numero de asiento (1-37): ");
    asiento = validarEnteroRango(1, 37);
    registrarVenta(asiento);
}

void mostrar(void) {
    int hayVendidos = 0;
    float descuento;
    const char *destinos[] = {"", "Riobamba", "Ambato", "Cuenca"};

    printf("\n--- ESTADO DE ASIENTOS ---\n");
    for (int i = 0; i < 37; i++) {
        if (!persona[i].vendido) {
            printf("Asiento %d: DISPONIBLE\n", i + 1);
            continue;
        }

        hayVendidos = 1;
        descuento = persona[i].precioBase * persona[i].porcentajeDescuento;
        printf("Asiento %d: VENDIDO | Destino: %s | Precio: $%.2f | Descuento: %.0f%% ($%.2f) | Precio final: $%.2f\n",
               persona[i].asiento,
               destinos[persona[i].destino],
               persona[i].precioBase,
               persona[i].porcentajeDescuento * 100.0f,
               descuento,
               persona[i].precio);
    }

    if (!hayVendidos) {
        printf("Todavia no hay asientos vendidos.\n");
    }
}
void buscar(void){
    int asiento;
    int indice;
    const char *destinos[] = {"", "Riobamba", "Ambato", "Cuenca"};
    const char *tipo;

    printf("Ingrese el numero de asiento que desea buscar (1-37): ");
    asiento = validarEnteroRango(1, 37);
    indice = asiento - 1;

    if (!persona[indice].vendido) {
        printf("No hay una venta registrada para el asiento %d; esta disponible.\n", asiento);
        return;
    }

    if (persona[indice].edad > 60) {
        tipo = "Tercera edad";
    } else if (persona[indice].esEstudiante) {
        tipo = "Estudiante";
    } else {
        tipo = "Adulto";
    }

    printf("\n--- REGISTRO DEL ASIENTO %d ---\n", persona[indice].asiento);
    printf("Destino: %s\n", destinos[persona[indice].destino]);
    printf("Tipo: %s\n", tipo);
    printf("Total pagado: $%.2f\n", persona[indice].precio);
}

void resumenVentas(void) {
    int asientosVendidos = 0;

    for (int i = 0; i < 37; i++) {
        if (persona[i].vendido) {
            asientosVendidos++;
        }
    }

    printf("\n--- RESUMEN DE CAJA ---\n");
    printf("Total cobrado: $%.2f\n", totalCobrado);
    printf("Total devuelto: $%.2f\n", totalDevuelto);
    printf("Recaudacion neta: $%.2f\n", totalCobrado - totalDevuelto);
    printf("Asientos vendidos actualmente: %d de 37\n", asientosVendidos);
}

void cambiarEstadoAsiento(void) {
    int asiento;
    int estado;
    int indice;

    printf("Ingrese el numero de asiento (1-37): ");
    asiento = validarEnteroRango(1, 37);
    indice = asiento - 1;

    printf("Estado deseado: 1=Vendido, 0=Disponible: ");
    estado = validarEnteroRango(0, 1);

    if (estado == 1) {
        if (persona[indice].vendido) {
            printf("El asiento %d ya esta vendido.\n", asiento);
            return;
        }
        registrarVenta(asiento);
        return;
    }

    if (!persona[indice].vendido) {
        printf("El asiento %d ya esta disponible.\n", asiento);
        return;
    }

    totalDevuelto += persona[indice].precio;
    printf("Asiento %d ahora disponible. Devolucion: $%.2f\n",
           asiento, persona[indice].precio);
    memset(&persona[indice], 0, sizeof persona[indice]);
}
