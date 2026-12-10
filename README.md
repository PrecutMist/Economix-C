# Economix-C

ECONOMIX es un programa de consola en C para administrar tus finanzas personales.
Puedes registrar, consultar, modificar y eliminar ingresos y gastos, ver cuánto
dinero te queda y seguir el avance de una meta de ahorro. El programa conserva
tus datos en archivos de texto y genera un reporte con tus movimientos y saldo.

## Compilar y ejecutar

Abre PowerShell en la carpeta del proyecto. Compila con GCC y ejecuta el programa con estos comandos.

```powershell
gcc -std=c99 -Wall -Wextra -Werror Chavez_Proyecto.c crud.c ingresos.c gastos.c funcionalidades.c -o Chavez_Proyecto.exe
.\Chavez_Proyecto.exe
```

Si ya compilaste el programa, basta con ejecutar la segunda línea.

## Datos de prueba

La carpeta trae dos ingresos, dos gastos y una meta de ahorro ficticios.
Al iniciar, la opcion 8 muestra un saldo de 1575.50 y un avance de 63.02 %
hacia la meta de 2500.00. Puedes practicar con las opciones 1 a 8,
generar el reporte con la 9 y guardar al salir con la 0.
