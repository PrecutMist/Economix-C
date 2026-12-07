/*
 * Proyecto: ECONOMIX - Administracion de finanzas personales
 * Archivo:  Chavez_Proyecto.c
 * Alumno:   Chavez Nunez Salvador
 * Boleta:   PENDIENTE
 * Grupo:    1BM1
 * Fecha:    06/12/2026
 *
 * Archivo principal: solo contiene el menu y las llamadas a las
 * bibliotecas. Etapa 2: carga, registro y listado de ingresos.
 */

#include <stdio.h>
#include <stdlib.h>
#include "crud.h"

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

/* main: carga los ingresos, atiende el menu y libera la memoria al salir. */
int main(void)
{
    int numIngresos;
    int exito;
    Ingreso *ingresos = cargarIngresos(ARCHIVO_INGRESOS, &numIngresos, &exito);
    int opcion;
    int tipo;

    if (!exito) {
        fprintf(stderr, "No se pudieron cargar los ingresos de %s.\n",
                ARCHIVO_INGRESOS);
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
                printf("Registrar gasto: pendiente (etapa 4).\n");
                break;
            case 3:
                listarIngresos(ingresos, numIngresos);
                break;
            case 4:
                printf("Consultar gastos: pendiente (etapa 4).\n");
                break;
            case 5:
                tipo = leerEntero("Es ingreso (1) o gasto (2)? ", 1, 2);
                if (feof(stdin) || ferror(stdin)) {
                    break;
                }
                switch (tipo) {
                    case 1:
                        printf("Modificar ingreso: pendiente (etapa 3).\n");
                        break;
                    case 2:
                        printf("Modificar gasto: pendiente (etapa 4).\n");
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
                        printf("Eliminar ingreso: pendiente (etapa 3).\n");
                        break;
                    case 2:
                        printf("Eliminar gasto: pendiente (etapa 4).\n");
                        break;
                    default:
                        break;
                }
                break;
            case 7:
                printf("Crear o reemplazar meta: pendiente (etapa 5).\n");
                break;
            case 8:
                printf("Consultar meta y saldo: pendiente (etapa 5).\n");
                break;
            case 9:
                printf("Generar reporte: pendiente (etapa 6).\n");
                break;
            case 0:
                printf("Saliendo de ECONOMIX.\n");
                break;
            default:
                printf("Opcion no valida.\n");
                break;
        }
    } while (opcion != 0 && !feof(stdin) && !ferror(stdin));

    liberarIngresos(ingresos);

    return 0;
}

