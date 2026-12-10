/*
 * Proyecto: ECONOMIX - Administracion de finanzas personales
 * Archivo:  Chavez_Proyecto.c
 * Alumno:   Chavez Nunez Salvador
 * Boleta:   PENDIENTE
 * Grupo:    1BM1
 * Fecha:    06/12/2026
 *
 * Archivo principal: solo contiene el menu y las llamadas a las
 * bibliotecas. Administra ingresos, gastos y una meta de ahorro.
 */

#include <stdio.h>
#include <stdlib.h>
#include "funcionalidades.h"

/* mostrarMenu: imprime el menu principal. */
void mostrarMenu(void)
{
    printf("\n");
    printf("================================\n");
    printf("          E C O N O M I X\n");
    printf("================================\n");
    printf("INGRESOS Y GASTOS\n");
    printf("1. Registrar ingreso\n");
    printf("2. Registrar gasto\n");
    printf("3. Consultar ingresos\n");
    printf("4. Consultar gastos\n");
    printf("5. Modificar ingreso o gasto\n");
    printf("6. Eliminar ingreso o gasto\n");
    printf("--------------------------------\n");
    printf("METAS\n");
    printf("7. Crear o reemplazar meta\n");
    printf("8. Consultar meta y saldo\n");
    printf("--------------------------------\n");
    printf("SISTEMA\n");
    printf("9. Generar reporte\n");
    printf("0. Guardar y salir\n");
    printf("================================\n");
}

/* main: carga los ingresos y gastos, atiende el menu y libera la memoria al salir. */
int main(void)
{
    int numIngresos;
    int exito;
    Ingreso *ingresos = cargarIngresos(ARCHIVO_INGRESOS, &numIngresos, &exito);
    int opcion;
    int tipo;
    int estadoSalida = EXIT_SUCCESS;

    if (!exito) {
        fprintf(stderr, "No se pudieron cargar los ingresos de %s.\n",
                ARCHIVO_INGRESOS);
        return EXIT_FAILURE;
    }

    int numGastos;
    Gasto *gastos = cargarGastos(ARCHIVO_GASTOS, &numGastos, &exito);
    if (!exito) {
        fprintf(stderr, "No se pudieron cargar los gastos de %s.\n", ARCHIVO_GASTOS);
        liberarIngresos(ingresos);
        return EXIT_FAILURE;
    }

    Meta meta;
    if (!cargarMeta(ARCHIVO_META, &meta)) {
        fprintf(stderr, "No se pudo cargar %s.\n", ARCHIVO_META);
        liberarIngresos(ingresos);
        liberarGastos(gastos);
        return EXIT_FAILURE;
    }

    do {
        mostrarMenu();
        opcion = leerEntero("Selecciona una opcion: ", 0, 9);

        switch (opcion) {
            case 1:
                ingresos = agregarIngreso(ingresos, &numIngresos);
                break;
            case 2:
                gastos = agregarGasto(gastos, &numGastos);
                break;
            case 3:
                consultarIngresos(ingresos, numIngresos);
                break;
            case 4:
                consultarGastos(gastos, numGastos);
                break;
            case 5:
                tipo = leerEntero("Es ingreso (1) o gasto (2)? ", 1, 2);
                if (feof(stdin) || ferror(stdin)) {
                    break;
                }
                switch (tipo) {
                    case 1:
                        modificarIngreso(ingresos, numIngresos);
                        break;
                    case 2:
                        modificarGasto(gastos, numGastos);
                        break;
                    default:
                        break;
                }
                break;
            case 6:
                tipo = leerEntero("Es ingreso (1) o gasto (2)? ", 1, 2);
                if (feof(stdin) || ferror(stdin)) {
                    break;
                }
                switch (tipo) {
                    case 1:
                        ingresos = eliminarIngreso(ingresos, &numIngresos);
                        break;
                    case 2:
                        gastos = eliminarGasto(gastos, &numGastos);
                        break;
                    default:
                        break;
                }
                break;
            case 7:
                crearMeta(&meta);
                break;
            case 8:
                consultarMeta(&meta, ingresos, numIngresos, gastos, numGastos);
                break;
            case 9:
                if (generarReporte(ARCHIVO_REPORTE, ingresos, numIngresos, gastos, numGastos, &meta)) {
                    printf("Reporte guardado en %s.\n", ARCHIVO_REPORTE);
                } else {
                    fprintf(stderr, "No se pudo guardar %s.\n", ARCHIVO_REPORTE);
                }
                break;
            case 0: {
                int guardoIngresos = guardarIngresos(ARCHIVO_INGRESOS, ingresos, numIngresos);
                int guardoGastos = guardarGastos(ARCHIVO_GASTOS, gastos, numGastos);
                int guardoMeta = guardarMeta(ARCHIVO_META, &meta);
                if (guardoIngresos && guardoGastos && guardoMeta) {
                    printf("Datos guardados. Saliendo de ECONOMIX.\n");
                } else {
                    if (!guardoIngresos) {
                        fprintf(stderr, "No se pudo guardar %s.\n", ARCHIVO_INGRESOS);
                    }
                    if (!guardoGastos) {
                        fprintf(stderr, "No se pudo guardar %s.\n", ARCHIVO_GASTOS);
                    }
                    if (!guardoMeta) {
                        fprintf(stderr, "No se pudo guardar %s.\n", ARCHIVO_META);
                    }
                    if (feof(stdin) || ferror(stdin)) {
                        estadoSalida = EXIT_FAILURE;
                    } else {
                        printf("Elige 0 para volver a intentar guardar.\n");
                        opcion = -1;
                    }
                }
                break;
            }
            default:
                printf("Opcion no valida.\n");
                break;
        }
    } while (opcion != 0 && !feof(stdin) && !ferror(stdin));

    liberarIngresos(ingresos);
    liberarGastos(gastos);

    return estadoSalida;
}

