/*
 * Proyecto: ECONOMIX
 * Alumno: Chavez Nunez Salvador
 * Boleta: PENDIENTE
 * Grupo: 1BM1
 * Fecha: 10/12/2026
 */

#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "crud_interno.h"

/*
 * analizarIngreso: lee una linea del archivo y valida sus cinco campos.
 * Recibe la linea y el destino. Regresa 1 si el registro es valido.
 */
static int analizarIngreso(const char *linea, Ingreso *p)
{
    long long id;
    int fin = 0;
    char fecha[11];

    if (sscanf(linea, "%10lld;%79[^;];%29[^;];%lf;%10[0-9/]%n", &id,
               p->concepto, p->fuente, &p->monto, fecha, &fin) != 5 ||
        linea[fin] != '\0' || id < 1 || id > INT_MAX ||
        !(p->monto > 0.0 && p->monto <= MONTO_MAXIMO) ||
        !analizarFecha(fecha, &p->fecha)) {
        return 0;
    }
    p->id = (int)id;
    return 1;
}

/*
 * ampliarIngresos: recibe un arreglo y su cantidad actual.
 * Regresa el arreglo con una posicion mas, o NULL si falla la reserva.
 */
Ingreso *ampliarIngresos(Ingreso *v, int n)
{
    size_t cantidad = (size_t)n + 1;

    if (n < 0 || n == INT_MAX || cantidad > (size_t)-1 / sizeof *v) {
        return NULL;
    }
    if (v == NULL) {
        return malloc(cantidad * sizeof *v);
    }
    return realloc(v, cantidad * sizeof *v);
}

/*
 * cargarIngresos: recibe la ruta y entrega la cantidad y el estado de carga.
 * Regresa el arreglo o NULL si esta vacio o si hubo un error.
 */
Ingreso *cargarIngresos(const char *ruta, int *n, int *exito)
{
    FILE *archivo = fopen(ruta, "r");
    Ingreso *v = NULL;
    Ingreso *nuevo;
    Ingreso ingreso;
    char linea[TAM_LINEA];
    int estado;
    int leido;
    unsigned long numLinea = 0;

    *n = 0;
    *exito = 0;
    if (archivo == NULL) {
        *exito = (errno == ENOENT);
        return NULL;
    }

    while ((estado = leerLinea(archivo, linea)) != 0) {
        numLinea++;
        if (estado < 0 || !analizarIngreso(linea, &ingreso)) {
            fprintf(stderr, "Aviso: se omite la linea %lu de %s.\n",
                    numLinea, ruta);
            continue;
        }
        nuevo = ampliarIngresos(v, *n);
        if (nuevo == NULL) {
            break;
        }
        v = nuevo;
        v[*n] = ingreso;
        (*n)++;
    }

    leido = !ferror(archivo);
    if (fclose(archivo) == 0 && leido && estado == 0) {
        *exito = 1;
    } else {
        liberarIngresos(v);
        v = NULL;
        *n = 0;
    }
    return v;
}

/*
 * guardarIngresos: escribe los n registros y reemplaza el archivo completo.
 * Recibe la ruta y el arreglo. Regresa 1 si se guardo o 0 si fallo.
 */
int guardarIngresos(const char *ruta, const Ingreso *v, int n)
{
    char *temporal = malloc(strlen(ruta) + sizeof ".tmp");
    char monto[TAM_LINEA];
    FILE *archivo;
    int i;
    int exito = 1;

    if (temporal == NULL) {
        return 0;
    }
    sprintf(temporal, "%s.tmp", ruta);
    archivo = fopen(temporal, "w");
    if (archivo == NULL) {
        free(temporal);
        return 0;
    }

    for (i = 0; i < n; i++) {
        formatearMonto(v[i].monto, monto);
        if (fprintf(archivo, "%d;%s;%s;%s;%02d/%02d/%04d\n",
                    v[i].id, v[i].concepto, v[i].fuente, monto,
                    v[i].fecha.dia, v[i].fecha.mes, v[i].fecha.anio) < 0) {
            exito = 0;
            break;
        }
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

/*
 * generarIdIngreso: recibe el arreglo y su cantidad de registros.
 * Regresa el mayor ID mas uno, o 0 si ya se alcanzo INT_MAX.
 */
int generarIdIngreso(const Ingreso *v, int n)
{
    int mayor = 0;
    int i;

    for (i = 0; i < n; i++) {
        if (v[i].id > mayor) {
            mayor = v[i].id;
        }
    }
    if (mayor == INT_MAX) {
        return 0;
    }
    return mayor + 1;
}

/*
 * agregarIngreso: captura y guarda un ingreso. Recibe el arreglo y la
 * cantidad por referencia. Regresa el arreglo original o el ampliado.
 */
Ingreso *agregarIngreso(Ingreso *v, int *n)
{
    Ingreso ingreso;
    Ingreso *nuevo;

    ingreso.id = generarIdIngreso(v, *n);
    if (ingreso.id == 0) {
        printf("No hay mas ID disponibles para ingresos.\n");
        return v;
    }
    leerTexto("Concepto: ", ingreso.concepto, LONG_CONCEPTO);
    if (ingreso.concepto[0] == '\0') {
        return v;
    }
    leerTexto("Fuente: ", ingreso.fuente, LONG_CORTO);
    if (ingreso.fuente[0] == '\0') {
        return v;
    }
    ingreso.monto = leerMonto("Monto: ");
    if (ingreso.monto == 0.0) {
        return v;
    }
    leerFecha("Fecha (dd/mm/aaaa): ", &ingreso.fecha);
    if (ingreso.fecha.anio == 0) {
        return v;
    }

    nuevo = ampliarIngresos(v, *n);
    if (nuevo == NULL) {
        printf("No hay memoria para registrar el ingreso.\n");
        return v;
    }
    nuevo[*n] = ingreso;
    if (guardarIngresos(ARCHIVO_INGRESOS, nuevo, *n + 1)) {
        (*n)++;
        printf("Ingreso registrado con ID %d.\n", ingreso.id);
    } else {
        printf("No se pudo guardar en %s. Se cancelo el alta.\n",
               ARCHIVO_INGRESOS);
    }
    return nuevo;
}

/*
 * mostrarIngreso: recibe un puntero al ingreso e imprime sus campos.
 */
void mostrarIngreso(const Ingreso *p)
{
    char monto[TAM_LINEA];

    formatearMonto(p->monto, monto);
    printf("%-4d %02d/%02d/%04d   %-24s %-18s %12s\n",
           p->id, p->fecha.dia, p->fecha.mes, p->fecha.anio,
           p->concepto, p->fuente, monto);
}

/*
 * listarIngresos: recibe el arreglo y su cantidad e imprime todos los ingresos.
 */
void listarIngresos(const Ingreso *v, int n)
{
    int i;

    if (n == 0) {
        printf("No hay ingresos registrados.\n");
        return;
    }
    printf("\nINGRESOS\n");
    printf("%-4s %-12s %-24s %-18s %12s\n",
           "ID", "Fecha", "Concepto", "Fuente", "Monto");
    for (i = 0; i < n; i++) {
        mostrarIngreso(&v[i]);
    }
}

/*
 * liberarIngresos: recibe el arreglo y libera su memoria.
 */
void liberarIngresos(Ingreso *v)
{
    free(v);
}

/* Busca el ID en v y devuelve su posicion, o -1 si no existe. */
int buscarIngresoPorId(const Ingreso *v, int n, int id)
{
    for (int i = 0; i < n; i++) {
        if (v[i].id == id) {
            return i;
        }
    }
    return -1;
}

/* Pide un ID, muestra el ingreso y devuelve su posicion o -1. */
static int seleccionarIngreso(const Ingreso *v, int n)
{
    int id = leerEntero("ID: ", 1, INT_MAX);
    if (feof(stdin) || ferror(stdin)) {
        return -1;
    }
    int pos = buscarIngresoPorId(v, n, id);
    if (pos == -1) {
        printf("ID no encontrado.\n");
    } else {
        mostrarIngreso(&v[pos]);
    }
    return pos;
}

/* Lista los registros al entrar y permite buscar por ID. */
void consultarIngresos(const Ingreso *v, int n)
{
    listarIngresos(v, n);
    if (n == 0) {
        return;
    }

    while (leerEntero("\n1. Buscar por ID\n0. Volver\nOpcion: ", 0, 1) == 1) {
        seleccionarIngreso(v, n);
    }
}

/* Edita un campo del ingreso recibido. El ID se conserva. */
void editarCamposIngreso(Ingreso *p)
{
    printf("1. Concepto\n2. Fuente\n3. Monto\n4. Fecha\n0. Volver\n");
    switch (leerEntero("Campo: ", 0, 4)) {
        case 1: leerTexto("Concepto: ", p->concepto, LONG_CONCEPTO); break;
        case 2: leerTexto("Fuente: ", p->fuente, LONG_CORTO); break;
        case 3: p->monto = leerMonto("Monto: "); break;
        case 4: leerFecha("Fecha: ", &p->fecha); break;
    }
}

/* Confirma y guarda un cambio. Recupera el original si falla la escritura. */
void modificarIngreso(Ingreso *v, int n)
{
    int pos = seleccionarIngreso(v, n);
    if (pos == -1 || !confirmar("Modificar este ingreso?")) {
        return;
    }
    Ingreso anterior = v[pos];
    editarCamposIngreso(&v[pos]);
    if (feof(stdin) || ferror(stdin)) {
        v[pos] = anterior;
        return;
    }
    if (!guardarIngresos(ARCHIVO_INGRESOS, v, n)) {
        v[pos] = anterior;
        printf("No se pudo guardar el cambio.\n");
    }
}

/* Elimina por ID, actualiza n y devuelve el arreglo resultante. */
Ingreso *eliminarIngreso(Ingreso *v, int *n)
{
    int pos = seleccionarIngreso(v, *n);
    if (pos == -1 || !confirmar("Eliminar este ingreso?")) {
        return v;
    }
    Ingreso eliminado = v[pos];
    for (int i = pos; i < *n - 1; i++) {
        v[i] = v[i + 1];
    }
    if (!guardarIngresos(ARCHIVO_INGRESOS, v, *n - 1)) {
        for (int i = *n - 1; i > pos; i--) {
            v[i] = v[i - 1];
        }
        v[pos] = eliminado;
        printf("No se pudo guardar la baja.\n");
        return v;
    }
    (*n)--;
    printf("Ingreso eliminado.\n");
    if (*n == 0) {
        free(v);
        return NULL;
    }
    Ingreso *reducido = realloc(v, *n * sizeof *v);
    return reducido != NULL ? reducido : v;
}
