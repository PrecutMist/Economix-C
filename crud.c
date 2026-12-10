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
#include "crud.h"

#define ANIO_MINIMO 1900
#define ANIO_MAXIMO 2100

/*
 * leerLinea: recibe un flujo y el arreglo de destino de TAM_LINEA.
 * Regresa 1 por linea completa, 0 al terminar y -1 si excede el espacio.
 */
static int leerLinea(FILE *flujo, char *linea)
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
static int analizarFecha(const char *texto, Fecha *fecha)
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
        if (fgets(linea, TAM_LINEA, stdin) == NULL) { return 0;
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
 * formatearMonto: recibe un monto y un arreglo de TAM_LINEA para
 * escribirlo con dos decimales cuando estos conservan su valor.
 */
static void formatearMonto(double monto, char *texto)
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
        printf("No se pudo guardar la baja.");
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

/* Operaciones de gastos (etapa 4). */
/*
 * analizarGasto: lee una linea del archivo y valida sus cinco campos.
 * Recibe la linea y el destino. Regresa 1 si el registro es valido.
 */
static int analizarGasto(const char *linea, Gasto *p)
{
    long long id;
    int fin = 0;
    char fecha[11];

    if (sscanf(linea, "%10lld;%79[^;];%29[^;];%lf;%10[0-9/]%n", &id,
               p->concepto, p->categoria, &p->monto, fecha, &fin) != 5 ||
        linea[fin] != '\0' || id < 1 || id > INT_MAX ||
        !(p->monto > 0.0 && p->monto <= MONTO_MAXIMO) ||
        !analizarFecha(fecha, &p->fecha)) {
        return 0;
    }
    p->id = (int)id;
    return 1;
}

/*
 * ampliarGastos: recibe un arreglo y su cantidad actual.
 * Regresa el arreglo con una posicion mas, o NULL si falla la reserva.
 */
Gasto *ampliarGastos(Gasto *v, int n)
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
 * cargarGastos: recibe la ruta y entrega la cantidad y el estado de carga.
 * Regresa el arreglo o NULL si esta vacio o si hubo un error.
 */
Gasto *cargarGastos(const char *ruta, int *n, int *exito)
{
    FILE *archivo = fopen(ruta, "r");
    Gasto *v = NULL;
    Gasto *nuevo;
    Gasto gasto;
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
        if (estado < 0 || !analizarGasto(linea, &gasto)) {
            fprintf(stderr, "Aviso: se omite la linea %lu de %s.\n",
                    numLinea, ruta);
            continue;
        }
        nuevo = ampliarGastos(v, *n);
        if (nuevo == NULL) {
            break;
        }
        v = nuevo;
        v[*n] = gasto;
        (*n)++;
    }

    leido = !ferror(archivo);
    if (fclose(archivo) == 0 && leido && estado == 0) {
        *exito = 1;
    } else {
        liberarGastos(v);
        v = NULL;
        *n = 0;
    }
    return v;
}

/*
 * guardarGastos: escribe los n registros y reemplaza el archivo completo.
 * Recibe la ruta y el arreglo. Regresa 1 si se guardo o 0 si fallo.
 */
int guardarGastos(const char *ruta, const Gasto *v, int n)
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
                    v[i].id, v[i].concepto, v[i].categoria, monto,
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
 * generarIdGasto: recibe el arreglo y su cantidad de registros.
 * Regresa el mayor ID mas uno, o 0 si ya se alcanzo INT_MAX.
 */
int generarIdGasto(const Gasto *v, int n)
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
 * agregarGasto: captura y guarda un gasto. Recibe el arreglo y la
 * cantidad por referencia. Regresa el arreglo original o el ampliado.
 */
Gasto *agregarGasto(Gasto *v, int *n)
{
    Gasto gasto;
    Gasto *nuevo;

    gasto.id = generarIdGasto(v, *n);
    if (gasto.id == 0) {
        printf("No hay mas ID disponibles para gastos.\n");
        return v;
    }
    leerTexto("Concepto: ", gasto.concepto, LONG_CONCEPTO);
    if (gasto.concepto[0] == '\0') {
        return v;
    }
    leerTexto("Categoria: ", gasto.categoria, LONG_CORTO);
    if (gasto.categoria[0] == '\0') {
        return v;
    }
    gasto.monto = leerMonto("Monto: ");
    if (gasto.monto == 0.0) {
        return v;
    }
    leerFecha("Fecha (dd/mm/aaaa): ", &gasto.fecha);
    if (gasto.fecha.anio == 0) {
        return v;
    }

    nuevo = ampliarGastos(v, *n);
    if (nuevo == NULL) {
        printf("No hay memoria para registrar el gasto.\n");
        return v;
    }
    nuevo[*n] = gasto;
    if (guardarGastos(ARCHIVO_GASTOS, nuevo, *n + 1)) {
        (*n)++;
        printf("Gasto registrado con ID %d.\n", gasto.id);
    } else {
        printf("No se pudo guardar en %s. Se cancelo el alta.\n",
               ARCHIVO_GASTOS);
    }
    return nuevo;
}

/*
 * mostrarGasto: recibe un puntero al gasto e imprime sus campos.
 */
void mostrarGasto(const Gasto *p)
{
    char monto[TAM_LINEA];

    formatearMonto(p->monto, monto);
    printf("%-4d %02d/%02d/%04d   %-24s %-18s %12s\n",
           p->id, p->fecha.dia, p->fecha.mes, p->fecha.anio,
           p->concepto, p->categoria, monto);
}

/*
 * listarGastos: recibe el arreglo y su cantidad e imprime todos los gastos.
 */
void listarGastos(const Gasto *v, int n)
{
    int i;

    if (n == 0) {
        printf("No hay gastos registrados.\n");
        return;
    }
    printf("\nGASTOS\n");
    printf("%-4s %-12s %-24s %-18s %12s\n",
           "ID", "Fecha", "Concepto", "Categoria", "Monto");
    for (i = 0; i < n; i++) {
        mostrarGasto(&v[i]);
    }
}

/*
 * liberarGastos: recibe el arreglo y libera su memoria.
 */
void liberarGastos(Gasto *v)
{
    free(v);
}

/* Busca el ID en v y devuelve su posicion, o -1 si no existe. */
int buscarGastoPorId(const Gasto *v, int n, int id)
{
    for (int i = 0; i < n; i++) {
        if (v[i].id == id) {
            return i;
        }
    }
    return -1;
}

/* Pide un ID, muestra el gasto y devuelve su posicion o -1. */
static int seleccionarGasto(const Gasto *v, int n)
{
    int id = leerEntero("ID: ", 1, INT_MAX);
    if (feof(stdin) || ferror(stdin)) {
        return -1;
    }
    int pos = buscarGastoPorId(v, n, id);
    if (pos == -1) {
        printf("ID no encontrado.\n");
    } else {
        mostrarGasto(&v[pos]);
    }
    return pos;
}

/* Lista los registros al entrar y permite buscar por ID. */
void consultarGastos(const Gasto *v, int n)
{
    listarGastos(v, n);
    if (n == 0) {
        return;
    }

    while (leerEntero("\n1. Buscar por ID\n0. Volver\nOpcion: ", 0, 1) == 1) {
        seleccionarGasto(v, n);
    }
}

/* Edita un campo del gasto recibido. El ID se conserva. */
void editarCamposGasto(Gasto *p)
{
    printf("1. Concepto\n2. Categoria\n3. Monto\n4. Fecha\n0. Volver\n");
    switch (leerEntero("Campo: ", 0, 4)) {
        case 1: leerTexto("Concepto: ", p->concepto, LONG_CONCEPTO); break;
        case 2: leerTexto("Categoria: ", p->categoria, LONG_CORTO); break;
        case 3: p->monto = leerMonto("Monto: "); break;
        case 4: leerFecha("Fecha: ", &p->fecha); break;
    }
}

/* Confirma y guarda un cambio. Recupera el original si falla la escritura. */
void modificarGasto(Gasto *v, int n)
{
    int pos = seleccionarGasto(v, n);
    if (pos == -1 || !confirmar("Modificar este gasto?")) {
        return;
    }
    Gasto anterior = v[pos];
    editarCamposGasto(&v[pos]);
    if (feof(stdin) || ferror(stdin)) {
        v[pos] = anterior;
        return;
    }
    if (!guardarGastos(ARCHIVO_GASTOS, v, n)) {
        v[pos] = anterior;
        printf("No se pudo guardar el cambio.\n");
    }
}

/* Elimina por ID, actualiza n y devuelve el arreglo resultante. */
Gasto *eliminarGasto(Gasto *v, int *n)
{
    int pos = seleccionarGasto(v, *n);
    if (pos == -1 || !confirmar("Eliminar este gasto?")) {
        return v;
    }
    Gasto eliminado = v[pos];
    for (int i = pos; i < *n - 1; i++) {
        v[i] = v[i + 1];
    }
    if (!guardarGastos(ARCHIVO_GASTOS, v, *n - 1)) {
        for (int i = *n - 1; i > pos; i--) {
            v[i] = v[i - 1];
        }
        v[pos] = eliminado;
        printf("No se pudo guardar la baja.");
        return v;
    }
    (*n)--;
    printf("Gasto eliminado.\n");
    if (*n == 0) {
        free(v);
        return NULL;
    }
    Gasto *reducido = realloc(v, *n * sizeof *v);
    return reducido != NULL ? reducido : v;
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
