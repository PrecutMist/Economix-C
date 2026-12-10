/* Proyecto: ECONOMIX | Alumno: Chavez Nunez Salvador
 * Boleta: PENDIENTE | Grupo: 1BM1 | Fecha: 10/12/2026
 */
#ifndef FUNCIONALIDADES_H
#define FUNCIONALIDADES_H

#include "crud.h"

#define ARCHIVO_REPORTE "reporte.txt"
#define TOLERANCIA 0.005

double totalIngresos(const Ingreso *v, int n);
double totalGastos(const Gasto *v, int n);
double calcularSaldo(const Ingreso *ing, int nIng, const Gasto *gas, int nGas);
double calcularProgreso(double saldo, double montoObjetivo);
int metaCompletada(double saldo, double montoObjetivo);
void crearMeta(Meta *meta);
void consultarMeta(const Meta *meta, const Ingreso *ing, int nIng, const Gasto *gas, int nGas);

int generarReporte(const char *ruta, const Ingreso *ing, int nIng,
                   const Gasto *gas, int nGas, const Meta *meta);

#endif

