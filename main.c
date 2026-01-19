#include <stdio.h>
#include "funciones.h"

int main() {
    Zona zonas[ZONAS];
    int op;

    cargarDatos(zonas);

    do {
        op = menu();

        switch (op) {
            case 1: ingresarDatos(zonas); break;
            case 2: monitoreoActual(zonas); break;
            case 3: promedioHistorico(zonas); break;
            case 4: prediccion24h(zonas); break;
            case 5: alertas(zonas); break;
            case 6: recomendaciones(zonas); break;
            case 7: exportarReporte(zonas); break;
            case 8:
                guardarDatos(zonas);
                printf("Datos guardados. Saliendo...\n");
                break;
            default:
                printf("Opcion invalida.\n");
        }

    } while (op != 8);

    return 0;
}
