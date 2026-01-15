#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_ZONAS 5
#define DIAS_HISTORICO 30
#define LIMITE_CO2 400
#define LIMITE_SO2 20
#define LIMITE_NO2 40
#define LIMITE_PM25 25

// Estructura para datos climáticos
typedef struct {
    float temperatura;
    float velocidad_viento;
    float humedad;
} Clima;

// Estructura para contaminantes
typedef struct {
    float co2;
    float so2;
    float no2;
    float pm25;
} Contaminante;

// Estructura para zona urbana
typedef struct {
    char nombre[50];
    Contaminante actual;
    Contaminante historico[DIAS_HISTORICO];
    Clima clima_actual;
    float prediccion_24h;
} Zona;

// Prototipos de funciones
void inicializarZonas(Zona *zonas);
void cargarDatosHistoricos(Zona *zonas);
void mostrarMenu();
void monitoreoActual(Zona *zonas);
void predecirContaminacion(Zona *zonas);
void emitirAlertas(Zona *zonas);
void calcularPromedios(Zona *zonas);
void generarRecomendaciones(Zona *zonas);
void exportarDatos(Zona *zonas);
float calcularIndiceZona(Contaminante c);
float predecirNivel(Zona *zona);

int main() {
    Zona zonas[NUM_ZONAS];
    int opcion;
    
    printf("=== SISTEMA DE GESTION DE CONTAMINACION DEL AIRE ===\n\n");
    
    inicializarZonas(zonas);
    cargarDatosHistoricos(zonas);
    
    do {
        mostrarMenu();
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);
        
        switch(opcion) {
            case 1:
                monitoreoActual(zonas);
                break;
            case 2:
                predecirContaminacion(zonas);
                break;
            case 3:
                emitirAlertas(zonas);
                break;
            case 4:
                calcularPromedios(zonas);
                break;
            case 5:
                generarRecomendaciones(zonas);
                break;
            case 6:
                exportarDatos(zonas);
                break;
            case 0:
                printf("\nSaliendo del sistema...\n");
                break;
            default:
                printf("\nOpcion invalida!\n");
        }
    } while(opcion != 0);
    
    return 0;
}

void inicializarZonas(Zona *zonas) {
    char nombres[NUM_ZONAS][50] = {
        "Centro Historico",
        "Zona Industrial",
        "Zona Residencial Norte",
        "Zona Comercial",
        "Periferia Sur"
    };
    
    srand(time(NULL));
    
    for(int i = 0; i < NUM_ZONAS; i++) {
        strcpy(zonas[i].nombre, nombres[i]);
        
        // Datos actuales simulados
        zonas[i].actual.co2 = 300 + (rand() % 200);
        zonas[i].actual.so2 = 10 + (rand() % 30);
        zonas[i].actual.no2 = 20 + (rand() % 40);
        zonas[i].actual.pm25 = 15 + (rand() % 30);
        
        // Clima actual
        zonas[i].clima_actual.temperatura = 15 + (rand() % 20);
        zonas[i].clima_actual.velocidad_viento = 5 + (rand() % 20);
        zonas[i].clima_actual.humedad = 40 + (rand() % 40);
        
        zonas[i].prediccion_24h = 0;
    }
}

void cargarDatosHistoricos(Zona *zonas) {
    for(int i = 0; i < NUM_ZONAS; i++) {
        for(int j = 0; j < DIAS_HISTORICO; j++) {
            zonas[i].historico[j].co2 = 280 + (rand() % 180);
            zonas[i].historico[j].so2 = 8 + (rand() % 25);
            zonas[i].historico[j].no2 = 18 + (rand() % 35);
            zonas[i].historico[j].pm25 = 12 + (rand() % 28);
        }
    }
}

void mostrarMenu() {
    printf("\n========================================\n");
    printf("           MENU PRINCIPAL\n");
    printf("========================================\n");
    printf("1. Monitoreo de contaminacion actual\n");
    printf("2. Prediccion de niveles futuros (24h)\n");
    printf("3. Alertas preventivas\n");
    printf("4. Promedios historicos (30 dias)\n");
    printf("5. Recomendaciones de mitigacion\n");
    printf("6. Exportar datos a archivo\n");
    printf("0. Salir\n");
    printf("========================================\n");
}

float calcularIndiceZona(Contaminante c) {
    float indice = 0;
    indice += (c.co2 / LIMITE_CO2) * 25;
    indice += (c.so2 / LIMITE_SO2) * 25;
    indice += (c.no2 / LIMITE_NO2) * 25;
    indice += (c.pm25 / LIMITE_PM25) * 25;
    return indice;
}

void monitoreoActual(Zona *zonas) {
    printf("\n=== MONITOREO ACTUAL DE CONTAMINACION ===\n\n");
    
    for(int i = 0; i < NUM_ZONAS; i++) {
        printf("Zona: %s\n", zonas[i].nombre);
        printf("  CO2: %.2f ppm %s\n", zonas[i].actual.co2, 
               zonas[i].actual.co2 > LIMITE_CO2 ? "[EXCEDE]" : "[OK]");
        printf("  SO2: %.2f ug/m3 %s\n", zonas[i].actual.so2,
               zonas[i].actual.so2 > LIMITE_SO2 ? "[EXCEDE]" : "[OK]");
        printf("  NO2: %.2f ug/m3 %s\n", zonas[i].actual.no2,
               zonas[i].actual.no2 > LIMITE_NO2 ? "[EXCEDE]" : "[OK]");
        printf("  PM2.5: %.2f ug/m3 %s\n", zonas[i].actual.pm25,
               zonas[i].actual.pm25 > LIMITE_PM25 ? "[EXCEDE]" : "[OK]");
        
        float indice = calcularIndiceZona(zonas[i].actual);
        printf("  Indice de calidad: %.2f%%\n", indice);
        printf("\n");
    }
}

float predecirNivel(Zona *zona) {
    float suma_ponderada = 0;
    float peso_total = 0;
    
    // Promedio ponderado: más peso a días recientes
    for(int i = 0; i < 7; i++) {
        float peso = 7 - i;
        float indice_dia = calcularIndiceZona(zona->historico[DIAS_HISTORICO - 1 - i]);
        suma_ponderada += indice_dia * peso;
        peso_total += peso;
    }
    
    float prediccion_base = suma_ponderada / peso_total;
    
    // Ajuste por clima
    float factor_clima = 1.0;
    if(zona->clima_actual.velocidad_viento < 10) {
        factor_clima += 0.15;  // Poco viento aumenta contaminación
    }
    if(zona->clima_actual.humedad > 70) {
        factor_clima += 0.1;   // Alta humedad retiene contaminantes
    }
    if(zona->clima_actual.temperatura > 28) {
        factor_clima += 0.1;   // Alta temperatura aumenta reacciones
    }
    
    return prediccion_base * factor_clima;
}

void predecirContaminacion(Zona *zonas) {
    printf("\n=== PREDICCION PROXIMAS 24 HORAS ===\n\n");
    
    for(int i = 0; i < NUM_ZONAS; i++) {
        zonas[i].prediccion_24h = predecirNivel(&zonas[i]);
        
        printf("Zona: %s\n", zonas[i].nombre);
        printf("  Indice actual: %.2f%%\n", calcularIndiceZona(zonas[i].actual));
        printf("  Prediccion 24h: %.2f%%\n", zonas[i].prediccion_24h);
        printf("  Tendencia: %s\n", 
               zonas[i].prediccion_24h > calcularIndiceZona(zonas[i].actual) ? 
               "AUMENTARA" : "DISMINUIRA");
        printf("\n");
    }
}

void emitirAlertas(Zona *zonas) {
    printf("\n=== ALERTAS PREVENTIVAS ===\n\n");
    int alertas = 0;
    
    for(int i = 0; i < NUM_ZONAS; i++) {
        if(zonas[i].prediccion_24h == 0) {
            zonas[i].prediccion_24h = predecirNivel(&zonas[i]);
        }
        
        if(zonas[i].prediccion_24h > 100) {
            printf("*** ALERTA ROJA - %s ***\n", zonas[i].nombre);
            printf("    Se prevé nivel critico: %.2f%%\n", zonas[i].prediccion_24h);
            printf("    Accion requerida inmediata\n\n");
            alertas++;
        } else if(zonas[i].prediccion_24h > 80) {
            printf("** ALERTA NARANJA - %s **\n", zonas[i].nombre);
            printf("   Se prevé nivel alto: %.2f%%\n", zonas[i].prediccion_24h);
            printf("   Precaucion necesaria\n\n");
            alertas++;
        }
    }
    
    if(alertas == 0) {
        printf("No hay alertas activas. Niveles dentro de lo aceptable.\n");
    }
}

void calcularPromedios(Zona *zonas) {
    printf("\n=== PROMEDIOS HISTORICOS (30 DIAS) ===\n\n");
    
    for(int i = 0; i < NUM_ZONAS; i++) {
        float prom_co2 = 0, prom_so2 = 0, prom_no2 = 0, prom_pm25 = 0;
        
        for(int j = 0; j < DIAS_HISTORICO; j++) {
            prom_co2 += zonas[i].historico[j].co2;
            prom_so2 += zonas[i].historico[j].so2;
            prom_no2 += zonas[i].historico[j].no2;
            prom_pm25 += zonas[i].historico[j].pm25;
        }
        
        prom_co2 /= DIAS_HISTORICO;
        prom_so2 /= DIAS_HISTORICO;
        prom_no2 /= DIAS_HISTORICO;
        prom_pm25 /= DIAS_HISTORICO;
        
        printf("Zona: %s\n", zonas[i].nombre);
        printf("  CO2 promedio: %.2f ppm (Limite OMS: %d)\n", prom_co2, LIMITE_CO2);
        printf("  SO2 promedio: %.2f ug/m3 (Limite OMS: %d)\n", prom_so2, LIMITE_SO2);
        printf("  NO2 promedio: %.2f ug/m3 (Limite OMS: %d)\n", prom_no2, LIMITE_NO2);
        printf("  PM2.5 promedio: %.2f ug/m3 (Limite OMS: %d)\n", prom_pm25, LIMITE_PM25);
        printf("\n");
    }
}

void generarRecomendaciones(Zona *zonas) {
    printf("\n=== RECOMENDACIONES DE MITIGACION ===\n\n");
    
    for(int i = 0; i < NUM_ZONAS; i++) {
        float indice = calcularIndiceZona(zonas[i].actual);
        
        if(indice > 100 || zonas[i].prediccion_24h > 100) {
            printf("Zona: %s - ACCION CRITICA\n", zonas[i].nombre);
            printf("  - Reducir trafico vehicular en 50%%\n");
            printf("  - Suspender actividades industriales\n");
            printf("  - Prohibir actividades al aire libre\n");
            printf("  - Implementar teletrabajo obligatorio\n\n");
        } else if(indice > 80 || zonas[i].prediccion_24h > 80) {
            printf("Zona: %s - ACCION PREVENTIVA\n", zonas[i].nombre);
            printf("  - Restringir trafico vehicular pesado\n");
            printf("  - Limitar horarios industriales\n");
            printf("  - Evitar ejercicio al aire libre\n\n");
        }
    }
}

void exportarDatos(Zona *zonas) {
    FILE *archivo = fopen("reporte_contaminacion.txt", "w");
    
    if(archivo == NULL) {
        printf("Error al crear el archivo\n");
        return;
    }
    
    fprintf(archivo, "========================================\n");
    fprintf(archivo, "REPORTE DE CONTAMINACION DEL AIRE\n");
    fprintf(archivo, "========================================\n\n");
    
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    char fecha[26];
    strftime(fecha, 26, "%Y-%m-%d %H:%M:%S", tm_info);
    fprintf(archivo, "Fecha del reporte: %s\n\n", fecha);
    
    for(int i = 0; i < NUM_ZONAS; i++) {
        fprintf(archivo, "ZONA: %s\n", zonas[i].nombre);
        fprintf(archivo, "----------------------------------------\n");
        fprintf(archivo, "Contaminantes actuales:\n");
        fprintf(archivo, "  CO2: %.2f ppm\n", zonas[i].actual.co2);
        fprintf(archivo, "  SO2: %.2f ug/m3\n", zonas[i].actual.so2);
        fprintf(archivo, "  NO2: %.2f ug/m3\n", zonas[i].actual.no2);
        fprintf(archivo, "  PM2.5: %.2f ug/m3\n", zonas[i].actual.pm25);
        fprintf(archivo, "\nCondiciones climaticas:\n");
        fprintf(archivo, "  Temperatura: %.2f C\n", zonas[i].clima_actual.temperatura);
        fprintf(archivo, "  Velocidad viento: %.2f km/h\n", zonas[i].clima_actual.velocidad_viento);
        fprintf(archivo, "  Humedad: %.2f%%\n", zonas[i].clima_actual.humedad);
        fprintf(archivo, "\nIndice de calidad: %.2f%%\n", calcularIndiceZona(zonas[i].actual));
        fprintf(archivo, "Prediccion 24h: %.2f%%\n\n", zonas[i].prediccion_24h);
    }
    
    fclose(archivo);
    printf("\nDatos exportados exitosamente a 'reporte_contaminacion.txt'\n");
}