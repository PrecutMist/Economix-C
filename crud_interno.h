/*
 * Proyecto: ECONOMIX
 * Alumno: Chavez Nunez Salvador
 * Boleta: PENDIENTE
 * Grupo: 1BM1
 * Fecha: 10/12/2026
 */

#ifndef CRUD_INTERNO_H
#define CRUD_INTERNO_H

#include <stdio.h>
#include "crud.h"

/* Funciones compartidas por crud.c, ingresos.c y gastos.c. */
int leerLinea(FILE *flujo, char *linea);
int analizarFecha(const char *texto, Fecha *fecha);
void formatearMonto(double monto, char *texto);

#endif
