/* Proyecto: ECONOMIX | Alumno: Chavez Nunez Salvador
 * Boleta: PENDIENTE | Grupo: 1BM1 | Fecha: 10/12/2026
 */

#include <stdio.h>
#include "funcionalidades.h"

/* Suma los montos de los n ingresos. */
double totalIngresos(const Ingreso *v, int n)
{
    double total = 0;
    for (int i = 0; i < n; i++) {
        total += v[i].monto;
    }
    return total;
}

/* Suma los montos de los n gastos. */
double totalGastos(const Gasto *v, int n)
{
    double total = 0;
    for (int i = 0; i < n; i++) {
        total += v[i].monto;
    }
    return total;
}

/* Devuelve lo disponible despues de restar los gastos a los ingresos. */
double calcularSaldo(const Ingreso *ing, int nIng, const Gasto *gas, int nGas)
{
    return totalIngresos(ing, nIng) - totalGastos(gas, nGas);
}

/* Devuelve el porcentaje del objetivo cubierto, entre 0 y 100. */
double calcularProgreso(double saldo, double montoObjetivo)
{
    if (saldo <= 0 || montoObjetivo <= 0) {
        return 0;
    }
    if (saldo >= montoObjetivo) {
        return 100;
    }
    return saldo / montoObjetivo * 100;
}

/* Devuelve 1 si el saldo alcanza el objetivo con tolerancia de medio centavo. */
int metaCompletada(double saldo, double montoObjetivo)
{
    return montoObjetivo > 0 && saldo + TOLERANCIA >= montoObjetivo;
}

/* Captura una meta y actualiza la actual cuando se guarda con exito. */
void crearMeta(Meta *meta)
{
    Meta nueva = {0};
    if (meta->id == 1) {
        printf("Meta actual: %s | Objetivo: %.2f\n", meta->nombre, meta->montoObjetivo);
        if (!confirmar("Reemplazar la meta actual?")) {
            return;
        }
    }
    leerTexto("Nombre de la meta: ", nueva.nombre, LONG_NOMBRE);
    if (nueva.nombre[0] == '\0') {
        return;
    }
    nueva.montoObjetivo = leerMonto("Monto objetivo: ");
    if (nueva.montoObjetivo <= 0) {
        return;
    }
    nueva.id = 1;
    if (guardarMeta(ARCHIVO_META, &nueva)) {
        *meta = nueva;
        printf("Meta guardada.\n");
    } else {
        printf("No se pudo guardar la meta.\n");
    }
}

/* Muestra el saldo actual y, cuando hay meta, su avance y estado. */
void consultarMeta(const Meta *meta, const Ingreso *ing, int nIng, const Gasto *gas, int nGas)
{
    double saldo = calcularSaldo(ing, nIng, gas, nGas);
    printf("Saldo disponible: %.2f\n", saldo);
    if (meta->id == 0) {
        printf("No hay meta activa.\n");
        return;
    }
    printf("Meta: %s\nObjetivo: %.2f\nProgreso: %.2f%%\nEstado: %s\n",
           meta->nombre, meta->montoObjetivo, calcularProgreso(saldo, meta->montoObjetivo),
           metaCompletada(saldo, meta->montoObjetivo) ? "COMPLETADO" : "PENDIENTE");
}

