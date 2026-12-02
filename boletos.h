#ifndef BOLETOS_H
#define BOLETOS_H

struct bote {
    int asiento;
    char id[11];
    int edad;
    int destino;
    int vendido;
    int esEstudiante;
    float precioBase;
    float porcentajeDescuento;
    float precio;
};

extern struct bote persona[37];

void limpiarBuffer(void);
void leerCadena(char *cadena, int tamaño);
int validarEnteroRango(int minimo, int maximo);
void compraVoltetos(void);
void mostrar(void);
void buscar(void);
void resumenVentas(void);
void cambiarEstadoAsiento(void);



#endif
