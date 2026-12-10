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

/* Escribe la meta y su avance en la salida indicada. */
static void escribirMeta(FILE *salida, const Meta *meta, double saldo)
{
    if (meta->id == 0) {
        fprintf(salida, "No hay meta activa.\n");
        return;
    }
    fprintf(salida, "Meta: %s\nObjetivo: %.2f\nProgreso: %.2f%%\nEstado: %s\n",
            meta->nombre, meta->montoObjetivo, calcularProgreso(saldo, meta->montoObjetivo),
            metaCompletada(saldo, meta->montoObjetivo) ? "COMPLETADO" : "PENDIENTE");
}

/* Muestra el saldo actual y el avance de la meta en consola. */
void consultarMeta(const Meta *meta, const Ingreso *ing, int nIng, const Gasto *gas, int nGas)
{
    double saldo = calcularSaldo(ing, nIng, gas, nGas);
    printf("Saldo disponible: %.2f\n", saldo);
    escribirMeta(stdout, meta, saldo);
}

/* Escribe el reporte en ruta. Devuelve 1 si pudo escribir y cerrar el archivo. */
int generarReporte(const char *ruta, const Ingreso *ing, int nIng,
                   const Gasto *gas, int nGas, const Meta *meta)
{
    FILE *archivo = fopen(ruta, "w");
    if (archivo == NULL) {
        return 0;
    }

    double ingresos = totalIngresos(ing, nIng);
    double gastos = totalGastos(gas, nGas);
    double saldo = ingresos - gastos;

    fprintf(archivo, "=========== ECONOMIX - REPORTE ===========\n\nINGRESOS\n");
    fprintf(archivo, "ID   Fecha        Concepto                 Fuente             Monto\n");
    for (int i = 0; i < nIng; i++) {
        const Ingreso *p = &ing[i];
        fprintf(archivo, "%-4d %02d/%02d/%04d   %-24s %-18s %.2f\n",
                p->id, p->fecha.dia, p->fecha.mes, p->fecha.anio,
                p->concepto, p->fuente, p->monto);
    }
    fprintf(archivo, "Total de ingresos: %.2f\n\nGASTOS\n", ingresos);
    fprintf(archivo, "ID   Fecha        Concepto                 Categoria          Monto\n");
    for (int i = 0; i < nGas; i++) {
        const Gasto *p = &gas[i];
        fprintf(archivo, "%-4d %02d/%02d/%04d   %-24s %-18s %.2f\n",
                p->id, p->fecha.dia, p->fecha.mes, p->fecha.anio,
                p->concepto, p->categoria, p->monto);
    }
    fprintf(archivo, "Total de gastos: %.2f\n\nSALDO DISPONIBLE: %.2f\n\n", gastos, saldo);
    escribirMeta(archivo, meta, saldo);

    int exito = !ferror(archivo);
    if (fclose(archivo) != 0) {
        exito = 0;
    }
    return exito;
}
