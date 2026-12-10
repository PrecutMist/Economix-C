/*
 * Proyecto: ECONOMIX - Administracion de finanzas personales
 * Archivo:  crud.c
 * Alumno:   Chavez Nunez Salvador
 * Boleta:   PENDIENTE
 * Grupo:    1BM1
 * Fecha:    06/12/2026
 *
 * Lectura validada (etapa 1) y operaciones de ingresos (etapa 2).
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <float.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "crud_interno.h"

#define ANIO_MINIMO 1900
#define ANIO_MAXIMO 2100

/*
 * leerLinea: recibe un flujo y el arreglo de destino de TAM_LINEA.
 * Regresa 1 por linea completa, 0 al terminar y -1 si excede el espacio.
 */
int leerLinea(FILE *flujo, char *linea)
{
    size_t longitud;
    int caracter;

    if (fgets(linea, TAM_LINEA, flujo) == NULL) {
        return 0;
    }
    longitud = strlen(linea);
    if (longitud == TAM_LINEA - 1 && linea[longitud - 1] != '\n') {
        while ((caracter = fgetc(flujo)) != '\n' && caracter != EOF) {
        }
        return -1;
    }
    while (longitud > 0 && (linea[longitud - 1] == '\n' || linea[longitud - 1] == '\r')) {
        linea[--longitud] = '\0';
    }
    return 1;
}

/*
 * finDeDato: recibe el resto de la linea tras una conversion.
 * Regresa 1 si solo quedan espacios o el fin de la cadena.
 */
static int finDeDato(const char *resto)
{
    while (isspace((unsigned char)*resto)) {
        resto++;
    }
    return *resto == '\0';
}

/*
 * leerEntero: pide un entero y repite hasta que este entre minimo y maximo.
 * Recibe: el mensaje, el minimo y el maximo permitidos.
 * Regresa: el entero validado, o el minimo al terminar la entrada.
 */
int leerEntero(const char *mensaje, int minimo, int maximo){
    char linea[TAM_LINEA];
    int estado;
    long numero;
    char *resto;

    for (;;) {
        printf("%s", mensaje);
        estado = leerLinea(stdin, linea);
        if (estado == 0) {
            return minimo;
        }
        errno = 0;
        numero = strtol(linea, &resto, 10);
        if (estado < 0 || resto == linea || !finDeDato(resto)) {
            printf("Entrada no valida. Escribe un numero entero.\n");
        } else if (errno == ERANGE || numero < minimo || numero > maximo) {
            printf("El numero debe estar entre %d y %d.\n", minimo, maximo);
        } else {
            return (int)numero;
        }
    }
}

/*
 * leerMonto: pide una cantidad y repite hasta que sea mayor que 0
 * y menor o igual a MONTO_MAXIMO.
 * Recibe: el mensaje.  Regresa: el monto validado, o 0 al terminar la entrada.
 */
double leerMonto(const char *mensaje){
    char linea[TAM_LINEA];
    double monto;
    char *resto;
    int estado;

    for (;;) {
        printf("%s", mensaje);
        estado = leerLinea(stdin, linea);
        if (estado == 0) {
            return 0.0;
        }
        monto = strtod(linea, &resto);
        if (estado < 0 || resto == linea || !finDeDato(resto)) {
            printf("Entrada no valida. Escribe un numero, por ejemplo 850.50\n");
        } else if (!(monto > 0.0 && monto <= MONTO_MAXIMO)) {
            printf("El monto debe ser mayor que 0 y no mayor que %.2f.\n", MONTO_MAXIMO);
        } else {
            return monto;
        }
    }
}

/*
 * leerTexto: pide un texto y repite hasta que no este vacio, no tenga
 * el caracter ; y quepa en destino (con el '\0').
 * Recibe: el mensaje, el arreglo destino (puntero) y su tamano tam.
 * Regresa: nada; el texto queda escrito en destino (vacio al terminar la entrada).
 */
void leerTexto(const char *mensaje, char *destino, int tam){
    char linea[TAM_LINEA];
    int longitud;
    int estado;
    int valido = 0;

    while (valido == 0) {
        printf("%s", mensaje);
        estado = leerLinea(stdin, linea);
        if (estado == 0) {
            destino[0] = '\0';
            return;
        }
        longitud = (int)strlen(linea);
        if (estado < 0 || longitud >= tam) {
            printf("El texto es demasiado largo (maximo %d caracteres).\n", tam - 1);
        } else if (longitud == 0) {
            printf("El texto no puede estar vacio.\n");
        } else if (strchr(linea, ';') != NULL) {
            printf("El texto no puede contener el caracter ;\n");
        } else {
            strcpy(destino, linea);
            valido = 1;
        }
    }
}

/*
 * diasDelMes: cuantos dias tiene un mes, considerando anios bisiestos.
 * Recibe: mes (1 a 12, ya validado) y anio.
 * Regresa: 28, 29, 30 o 31.
 */
int diasDelMes(int mes, int anio)
{
    int dias;

    switch (mes) {
        case 4:
        case 6:
        case 9:
        case 11:
            dias = 30;
            break;
        case 2:
            if ((anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0) {
                dias = 29;
            } else {
                dias = 28;
            }
            break;
        default:
            dias = 31;
            break;
    }
    return dias;
}

/*
 * analizarFecha: recibe el texto y el destino para una fecha dd/mm/aaaa.
 * Regresa 1 si el formato y la fecha son validos, o 0 si no.
 */
int analizarFecha(const char *texto, Fecha *fecha)
{
    Fecha captura;
    int i;

    if (strlen(texto) != 10 || texto[2] != '/' || texto[5] != '/') {
        return 0;
    }
    for (i = 0; i < 10; i++) {
        if (i != 2 && i != 5 && !isdigit((unsigned char)texto[i])) {
            return 0;
        }
    }
    if (sscanf(texto, "%2d/%2d/%4d", &captura.dia, &captura.mes,
               &captura.anio) != 3 ||
        captura.anio < ANIO_MINIMO || captura.anio > ANIO_MAXIMO ||
        captura.mes < 1 || captura.mes > 12 ||
        captura.dia < 1 || captura.dia > diasDelMes(captura.mes, captura.anio)) {
        return 0;
    }
    *fecha = captura;
    return 1;
}

/*
 * leerFecha: recibe un mensaje y el destino para una fecha dd/mm/aaaa.
 * Repite hasta leer una fecha valida o deja el anio en 0 al terminar la entrada.
 */
void leerFecha(const char *mensaje, Fecha *fecha)
{
    char linea[TAM_LINEA];
    int estado;

    for (;;) {
        printf("%s", mensaje);
        estado = leerLinea(stdin, linea);
        if (estado == 0) {
            fecha->anio = 0;
            return;
        }
        if (estado > 0 && analizarFecha(linea, fecha)) {
            return;
        }
        printf("Fecha no valida. Usa dd/mm/aaaa (anios %d a %d).\n",
               ANIO_MINIMO, ANIO_MAXIMO);
    }
}

/*
 * confirmar: hace una pregunta y repite hasta recibir S o N
 * (mayuscula o minuscula; cuenta la primera letra).
 * Recibe: el mensaje.  Regresa: 1 si respondio S, 0 si respondio N.
 */
int confirmar(const char *mensaje)
{
    char linea[TAM_LINEA];
    int respuesta = -1;

    while (respuesta == -1) {
        printf("%s (S/N): ", mensaje);
        int estado = leerLinea(stdin, linea);
        if (estado == 0) {
            return 0;
        }
        if (estado < 0) {
            printf("Responde con S o N.\n");
            continue;
        }
        switch (toupper((unsigned char)linea[0])) {
            case 'S':
                respuesta = 1;
                break;
            case 'N':
                respuesta = 0;
                break;
            default:
                printf("Responde con S o N.\n");
                break;
        }
    }
    return respuesta;
}

/*
 * formatearMonto: recibe un monto y un arreglo de TAM_LINEA para
 * escribirlo con dos decimales cuando estos conservan su valor.
 */
void formatearMonto(double monto, char *texto)
{
    int precision;

    snprintf(texto, TAM_LINEA, "%.2f", monto);
    if (strtod(texto, NULL) != monto) {
        for (precision = DBL_DIG; precision <= DECIMAL_DIG; precision++) {
            snprintf(texto, TAM_LINEA, "%.*g", precision, monto);
            if (strtod(texto, NULL) == monto) {
                break;
            }
        }
    }
}

/* Carga la meta activa. Un archivo ausente o vacio representa una meta inactiva. */
int cargarMeta(const char *ruta, Meta *meta)
{
    FILE *archivo = fopen(ruta, "r");
    Meta leida = {0};
    if (archivo == NULL) {
        if (errno != ENOENT) {
            return 0;
        }
        *meta = leida;
        return 1;
    }
    char linea[TAM_LINEA];
    int estado = leerLinea(archivo, linea);
    int exito = estado == 0;
    if (estado == 1) {
        int inicioMonto = 0;
        if (sscanf(linea, "1;%79[^;];%n", leida.nombre, &inicioMonto) == 1 && inicioMonto > 0) {
            char *fin;
            leida.montoObjetivo = strtod(linea + inicioMonto, &fin);
            exito = leida.montoObjetivo > 0 && leida.montoObjetivo <= MONTO_MAXIMO
                && finDeDato(fin) && fgetc(archivo) == EOF;
            leida.id = 1;
        }
    }
    if (ferror(archivo)) {
        exito = 0;
    }
    if (fclose(archivo) != 0) {
        exito = 0;
    }
    if (exito) {
        *meta = leida;
    }
    return exito;
}

/* Guarda id, nombre y objetivo. Devuelve 1 si se reemplazo el archivo completo. */
int guardarMeta(const char *ruta, const Meta *meta)
{
    char *temporal = malloc(strlen(ruta) + sizeof ".tmp");
    if (temporal == NULL) {
        return 0;
    }
    sprintf(temporal, "%s.tmp", ruta);
    FILE *archivo = fopen(temporal, "w");
    if (archivo == NULL) {
        free(temporal);
        return 0;
    }
    int exito = 1;
    if (meta->id == 1) {
        char monto[TAM_LINEA];
        formatearMonto(meta->montoObjetivo, monto);
        exito = fprintf(archivo, "1;%s;%s\n", meta->nombre, monto) >= 0;
    }
    if (fclose(archivo) != 0) {
        exito = 0;
    }
    if (exito) {
#ifdef _WIN32
        exito = MoveFileExA(temporal, ruta, MOVEFILE_REPLACE_EXISTING) != 0;
#else
        exito = rename(temporal, ruta) == 0;
#endif
    }
    if (!exito) {
        remove(temporal);
    }
    free(temporal);
    return exito;
}
