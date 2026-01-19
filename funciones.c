#include <stdio.h>
#include "funciones.h"

int menu() {
    int op;
    printf("\n===== SISTEMA CONTAMINACION DEL AIRE =====\n");
    printf("1. Ingresar datos por zona\n");
    printf("2. Monitoreo actual (comparar con limites)\n");
    printf("3. Promedio historico (ultimos 30 dias)\n");
    printf("4. Prediccion 24h (promedio ponderado simple)\n");
    printf("5. Alertas preventivas (actual y prediccion)\n");
    printf("6. Recomendaciones\n");
    printf("7. Exportar reporte (txt)\n");
    printf("8. Guardar y salir\n");
    printf("Opcion: ");
    scanf("%d", &op);
    return op;
}

/* ===== ARCHIVOS ===== */
void cargarDatos(Zona zonas[]) {
    FILE *f;
    int i;

    for (i = 0; i < ZONAS; i++) {
        zonas[i].idZona = i + 1;
        zonas[i].total = 0;
    }

    f = fopen("datos.dat", "rb");
    if (f == NULL) return;

    fread(zonas, sizeof(Zona), ZONAS, f);
    fclose(f);
}

void guardarDatos(Zona zonas[]) {
    FILE *f = fopen("datos.dat", "wb");
    if (f == NULL) {
        printf("Error al guardar datos.dat\n");
        return;
    }
    fwrite(zonas, sizeof(Zona), ZONAS, f);
    fclose(f);
}

/* ===== OPCION 1 ===== */
void ingresarDatos(Zona zonas[]) {
    int z, i;
    Registro r;

    printf("Zona (1-%d): ", ZONAS);
    scanf("%d", &z);

    if (z < 1 || z > ZONAS) {
        printf("Zona invalida.\n");
        return;
    }

    i = z - 1;

    
    if (zonas[i].total == MAX_DIAS) {
        int k;
        for (k = 1; k < MAX_DIAS; k++) {
            zonas[i].hist[k - 1] = zonas[i].hist[k];
        }
        zonas[i].total = MAX_DIAS - 1;
    }

    r.dia = zonas[i].total + 1; 

    printf("CO2 (ppm): "); scanf("%f", &r.co2);
    printf("SO2 (ug/m3): "); scanf("%f", &r.so2);
    printf("NO2 (ug/m3): "); scanf("%f", &r.no2);
    printf("PM2.5 (ug/m3): "); scanf("%f", &r.pm25);

    printf("Temperatura (C): "); scanf("%f", &r.temp);
    printf("Viento (m/s): "); scanf("%f", &r.viento);
    printf("Humedad (%%): "); scanf("%f", &r.humedad);

    zonas[i].hist[zonas[i].total] = r;
    zonas[i].total++;

    printf("Datos ingresados en Zona %d.\n", z);
}

/* ===== OPCION 2 ===== */
void monitoreoActual(Zona zonas[]) {
    int i;

    printf("\n--- MONITOREO ACTUAL ---\n");
    printf("Limites: CO2<=%.0f | SO2<=%.0f | NO2<=%.0f | PM2.5<=%.0f\n",
           LIM_CO2, LIM_SO2, LIM_NO2, LIM_PM25);

    for (i = 0; i < ZONAS; i++) {
        if (zonas[i].total == 0) {
            printf("\nZona %d: Sin datos.\n", zonas[i].idZona);
        } else {
            Registro u = zonas[i].hist[zonas[i].total - 1];
            printf("\nZona %d (dia %d): CO2=%.2f SO2=%.2f NO2=%.2f PM2.5=%.2f\n",
                   zonas[i].idZona, u.dia, u.co2, u.so2, u.no2, u.pm25);

            printf("  CO2: %s\n",  (u.co2  > LIM_CO2)  ? "EXCEDE" : "OK");
            printf("  SO2: %s\n",  (u.so2  > LIM_SO2)  ? "EXCEDE" : "OK");
            printf("  NO2: %s\n",  (u.no2  > LIM_NO2)  ? "EXCEDE" : "OK");
            printf("  PM2.5: %s\n",(u.pm25 > LIM_PM25) ? "EXCEDE" : "OK");
        }
    }
}

/* ===== OPCION 3 ===== */
void promedioHistorico(Zona zonas[]) {
    int i, j;
    float pco2, pso2, pno2, ppm;

    printf("\n--- PROMEDIO HISTORICO (ULTIMOS 30) ---\n");

    for (i = 0; i < ZONAS; i++) {
        if (zonas[i].total == 0) {
            printf("\nZona %d: Sin datos.\n", zonas[i].idZona);
            continue;
        }

        pco2 = pso2 = pno2 = ppm = 0;

        for (j = 0; j < zonas[i].total; j++) {
            pco2 += zonas[i].hist[j].co2;
            pso2 += zonas[i].hist[j].so2;
            pno2 += zonas[i].hist[j].no2;
            ppm  += zonas[i].hist[j].pm25;
        }

        pco2 /= zonas[i].total;
        pso2 /= zonas[i].total;
        pno2 /= zonas[i].total;
        ppm  /= zonas[i].total;

        printf("\nZona %d: Promedios -> CO2=%.2f SO2=%.2f NO2=%.2f PM2.5=%.2f\n",
               zonas[i].idZona, pco2, pso2, pno2, ppm);

        printf("Comparacion: CO2=%s SO2=%s NO2=%s PM2.5=%s\n",
               (pco2 > LIM_CO2) ? "EXCEDE" : "OK",
               (pso2 > LIM_SO2) ? "EXCEDE" : "OK",
               (pno2 > LIM_NO2) ? "EXCEDE" : "OK",
               (ppm  > LIM_PM25)? "EXCEDE" : "OK");
    }
}

/* ===== OPCION 4 ===== */

void prediccion24h(Zona zonas[]) {
    int i;
    printf("\n--- PREDICCION 24H (SIMPLE) ---\n");

    for (i = 0; i < ZONAS; i++) {
        if (zonas[i].total == 0) {
            printf("\nZona %d: Sin datos.\n", zonas[i].idZona);
            continue;
        }

        if (zonas[i].total == 1) {
            Registro r = zonas[i].hist[0];
            printf("\nZona %d: Prediccion= (igual al ultimo) CO2=%.2f SO2=%.2f NO2=%.2f PM2.5=%.2f\n",
                   zonas[i].idZona, r.co2, r.so2, r.no2, r.pm25);
        } else {
            Registro a, b, c;
            float co2, so2, no2, pm25;
            float vientoProm;

            if (zonas[i].total == 2) {
                a = zonas[i].hist[0];
                b = zonas[i].hist[1];

                co2 = (1*a.co2 + 2*b.co2) / 3;
                so2 = (1*a.so2 + 2*b.so2) / 3;
                no2 = (1*a.no2 + 2*b.no2) / 3;
                pm25= (1*a.pm25+ 2*b.pm25)/ 3;
                vientoProm = (a.viento + b.viento) / 2;
            } else {
                a = zonas[i].hist[zonas[i].total - 3];
                b = zonas[i].hist[zonas[i].total - 2];
                c = zonas[i].hist[zonas[i].total - 1];

                co2 = (1*a.co2 + 2*b.co2 + 3*c.co2) / 6;
                so2 = (1*a.so2 + 2*b.so2 + 3*c.so2) / 6;
                no2 = (1*a.no2 + 2*b.no2 + 3*c.no2) / 6;
                pm25= (1*a.pm25+ 2*b.pm25+ 3*c.pm25)/ 6;
                vientoProm = (a.viento + b.viento + c.viento) / 3;
            }

            if (vientoProm < 2.0) {
                no2 *= 1.05f;
                pm25 *= 1.05f;
            }

            printf("\nZona %d: Prediccion 24h -> CO2=%.2f SO2=%.2f NO2=%.2f PM2.5=%.2f\n",
                   zonas[i].idZona, co2, so2, no2, pm25);
        }
    }
}

/* ===== OPCION 5 ===== */
void alertas(Zona zonas[]) {
    int i;
    int hubo = 0;

    printf("\n--- ALERTAS PREVENTIVAS ---\n");

    for (i = 0; i < ZONAS; i++) {
        if (zonas[i].total == 0) continue;

        Registro u = zonas[i].hist[zonas[i].total - 1];

        /* alerta actual */
        int alertaActual = (u.co2 > LIM_CO2) || (u.so2 > LIM_SO2) || (u.no2 > LIM_NO2) || (u.pm25 > LIM_PM25);

        if (alertaActual) {
            hubo = 1;
            printf("\n[ALERTA ACTUAL] Zona %d\n", zonas[i].idZona);
            if (u.co2  > LIM_CO2)  printf(" - CO2 excede limite\n");
            if (u.so2  > LIM_SO2)  printf(" - SO2 excede limite\n");
            if (u.no2  > LIM_NO2)  printf(" - NO2 excede limite\n");
            if (u.pm25 > LIM_PM25) printf(" - PM2.5 excede limite\n");
        }

        if (zonas[i].total >= 2) {
            Registro a, b, c;
            float co2, so2, no2, pm25;
            float vientoProm;

            if (zonas[i].total == 2) {
                a = zonas[i].hist[0];
                b = zonas[i].hist[1];
                co2 = (1*a.co2 + 2*b.co2) / 3;
                so2 = (1*a.so2 + 2*b.so2) / 3;
                no2 = (1*a.no2 + 2*b.no2) / 3;
                pm25= (1*a.pm25+ 2*b.pm25)/ 3;
                vientoProm = (a.viento + b.viento) / 2;
            } else {
                a = zonas[i].hist[zonas[i].total - 3];
                b = zonas[i].hist[zonas[i].total - 2];
                c = zonas[i].hist[zonas[i].total - 1];
                co2 = (1*a.co2 + 2*b.co2 + 3*c.co2) / 6;
                so2 = (1*a.so2 + 2*b.so2 + 3*c.so2) / 6;
                no2 = (1*a.no2 + 2*b.no2 + 3*c.no2) / 6;
                pm25= (1*a.pm25+ 2*b.pm25+ 3*c.pm25)/ 6;
                vientoProm = (a.viento + b.viento + c.viento) / 3;
            }

            if (vientoProm < 2.0) { no2 *= 1.05f; pm25 *= 1.05f; }

            int alertaPred = (co2 > LIM_CO2) || (so2 > LIM_SO2) || (no2 > LIM_NO2) || (pm25 > LIM_PM25);

            if (alertaPred) {
                hubo = 1;
                printf("\n[ALERTA PREDICCION 24H] Zona %d\n", zonas[i].idZona);
                if (co2  > LIM_CO2)  printf(" - CO2 excederia limite\n");
                if (so2  > LIM_SO2)  printf(" - SO2 excederia limite\n");
                if (no2  > LIM_NO2)  printf(" - NO2 excederia limite\n");
                if (pm25 > LIM_PM25) printf(" - PM2.5 excederia limite\n");
            }
        }
    }

    if (!hubo) printf("No hay alertas con los datos actuales.\n");
}

/* ===== OPCION 6 ===== */
void recomendaciones(Zona zonas[]) {
    int i;
    printf("\n--- RECOMENDACIONES ---\n");

    for (i = 0; i < ZONAS; i++) {
        if (zonas[i].total == 0) continue;

        Registro u = zonas[i].hist[zonas[i].total - 1];

        printf("\nZona %d:\n", zonas[i].idZona);

        if (u.pm25 > LIM_PM25) {
            printf(" - Evitar actividades al aire libre y usar mascarilla en zonas con humo/polvo.\n");
            printf(" - Controlar quemas y polvo (limpieza, riego de vias, etc.).\n");
        }
        if (u.no2 > LIM_NO2) {
            printf(" - Reducir trafico: rutas alternas, transporte publico, control vehicular.\n");
        }
        if (u.so2 > LIM_SO2) {
            printf(" - Supervisar fuentes industriales y limitar emisiones temporalmente.\n");
        }
        if (u.co2 > LIM_CO2) {
            printf(" - Promover movilidad sostenible y reducir congestion vehicular.\n");
        }

        if (u.co2 <= LIM_CO2 && u.so2 <= LIM_SO2 && u.no2 <= LIM_NO2 && u.pm25 <= LIM_PM25) {
            printf(" - Niveles OK. Mantener monitoreo.\n");
        }
    }
}

/* ===== OPCION 7 ===== */
void exportarReporte(Zona zonas[]) {
    FILE *f = fopen("reporte_contaminacion.txt", "w");
    int i;

    if (f == NULL) {
        printf("No se pudo crear reporte_contaminacion.txt\n");
        return;
    }

    fprintf(f, "REPORTE - CONTAMINACION DEL AIRE (ZONAS)\n");
    fprintf(f, "Limites: CO2<=%.0f SO2<=%.0f NO2<=%.0f PM2.5<=%.0f\n\n",
            LIM_CO2, LIM_SO2, LIM_NO2, LIM_PM25);

    for (i = 0; i < ZONAS; i++) {
        fprintf(f, "Zona %d:\n", zonas[i].idZona);

        if (zonas[i].total == 0) {
            fprintf(f, "  Sin datos\n\n");
            continue;
        }

        /* ultimo */
        {
            Registro u = zonas[i].hist[zonas[i].total - 1];
            fprintf(f, "  Ultimo: CO2=%.2f SO2=%.2f NO2=%.2f PM2.5=%.2f\n",
                    u.co2, u.so2, u.no2, u.pm25);
        }

        {
            int j;
            float pco2=0, pso2=0, pno2=0, ppm=0;

            for (j = 0; j < zonas[i].total; j++) {
                pco2 += zonas[i].hist[j].co2;
                pso2 += zonas[i].hist[j].so2;
                pno2 += zonas[i].hist[j].no2;
                ppm  += zonas[i].hist[j].pm25;
            }
            pco2 /= zonas[i].total;
            pso2 /= zonas[i].total;
            pno2 /= zonas[i].total;
            ppm  /= zonas[i].total;

            fprintf(f, "  Promedio: CO2=%.2f SO2=%.2f NO2=%.2f PM2.5=%.2f\n\n",
                    pco2, pso2, pno2, ppm);
        }
    }

    fclose(f);
    printf("Reporte creado: reporte_contaminacion.txt\n");
}
