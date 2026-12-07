/*
 * Proyecto: ECONOMIX - Administracion de finanzas personales
 * Archivo:  crud.h
 * Alumno:   Chavez Nunez Salvador
 * Boleta:   PENDIENTE
 * Grupo:    1BM1
 * Fecha:    06/12/2026
 *
 * Constantes, estructuras y prototipos de la biblioteca crud.
 * Las declaraciones de etapas posteriores quedan pendientes.
 */

#ifndef CRUD_H
#define CRUD_H

#define LONG_CONCEPTO 80
#define LONG_CORTO 30
#define LONG_NOMBRE 80
#define TAM_LINEA 256
#define MONTO_MAXIMO 1000000000.0
#define ARCHIVO_INGRESOS "ingresos.txt"
#define ARCHIVO_GASTOS "gastos.txt"
#define ARCHIVO_META "meta.txt"

typedef struct {
    int dia;
    int mes;
    int anio;
} Fecha;

typedef struct {
    int id;
    char concepto[LONG_CONCEPTO];
    char fuente[LONG_CORTO];
    double monto;
    Fecha fecha;            /* estructura anidada */
} Ingreso;

typedef struct {
    int id;
    char concepto[LONG_CONCEPTO];
    char categoria[LONG_CORTO];
    double monto;
    Fecha fecha;            /* estructura anidada */
} Gasto;

typedef struct {
    int id;                 /* 0 = no hay meta, 1 = meta activa */
    char nombre[LONG_NOMBRE];
    double montoObjetivo;
} Meta;

/* ---- Lectura y validacion de datos ---- */
int leerEntero(const char *mensaje, int minimo, int maximo);
double leerMonto(const char *mensaje);
void leerTexto(const char *mensaje, char *destino, int tam);
int diasDelMes(int mes, int anio);
void leerFecha(const char *mensaje, Fecha *fecha);
int confirmar(const char *mensaje);

/* ---- Ingresos ---- */
Ingreso *ampliarIngresos(Ingreso *v, int n);
Ingreso *cargarIngresos(const char *ruta, int *n, int *exito);
int guardarIngresos(const char *ruta, const Ingreso *v, int n);
int generarIdIngreso(const Ingreso *v, int n);
int buscarIngresoPorId(const Ingreso *v, int n, int id);
void buscarIngresoPorConcepto(const Ingreso *v, int n);
Ingreso *agregarIngreso(Ingreso *v, int *n);
void mostrarIngreso(const Ingreso *p);
void listarIngresos(const Ingreso *v, int n);
void consultarIngresos(const Ingreso *v, int n);
void editarCamposIngreso(Ingreso *p);
void modificarIngreso(Ingreso *v, int n);
Ingreso *eliminarIngreso(Ingreso *v, int *n);
void liberarIngresos(Ingreso *v);

/* ---- Gastos (mismo patron que ingresos) ---- */
Gasto *ampliarGastos(Gasto *v, int n);
Gasto *cargarGastos(const char *ruta, int *n, int *exito);
int guardarGastos(const char *ruta, const Gasto *v, int n);
int generarIdGasto(const Gasto *v, int n);
int buscarGastoPorId(const Gasto *v, int n, int id);
void buscarGastoPorConcepto(const Gasto *v, int n);
Gasto *agregarGasto(Gasto *v, int *n);
void mostrarGasto(const Gasto *p);
void listarGastos(const Gasto *v, int n);
void consultarGastos(const Gasto *v, int n);
void editarCamposGasto(Gasto *p);
void modificarGasto(Gasto *v, int n);
Gasto *eliminarGasto(Gasto *v, int *n);
void liberarGastos(Gasto *v);

/* ---- Persistencia de la meta ---- */
int cargarMeta(const char *ruta, Meta *meta);
int guardarMeta(const char *ruta, const Meta *meta);

#endif
