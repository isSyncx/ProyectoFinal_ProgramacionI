#ifndef FUNCIONES_H
#define FUNCIONES_H

#define ZONAS 5
#define MAX_DIAS 30

/* Limites */
#define LIM_CO2   1000.0
#define LIM_SO2   40.0
#define LIM_NO2   25.0
#define LIM_PM25  15.0

typedef struct {
    int dia;        
    float co2;
    float so2;
    float no2;
    float pm25;
    float temp;
    float viento;
    float humedad;
} Registro;

typedef struct {
    int idZona;                 
    int total;                
    Registro hist[MAX_DIAS];    
} Zona;

/* menu */
int menu();

/* archivos */
void cargarDatos(Zona zonas[]);
void guardarDatos(Zona zonas[]);

/* opciones */
void ingresarDatos(Zona zonas[]);
void monitoreoActual(Zona zonas[]);
void promedioHistorico(Zona zonas[]);
void prediccion24h(Zona zonas[]);
void alertas(Zona zonas[]);
void recomendaciones(Zona zonas[]);
void exportarReporte(Zona zonas[]);

#endif
