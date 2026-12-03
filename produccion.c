/*
   Actividad evaluativa RC1 - ISWZ1102 - Programacion I
   Estudiantes: Carlos Fuertes y Kevin Tinesaray
   Caso: produccion de componentes electronicos.

   Se usa una linea secuencial y un recurso comun medido en unidades.
   El tiempo se ingresa en minutos. Los datos duran solo esta ejecucion.
   No se utilizan struct, archivos, memoria dinamica ni busquedas de biblioteca.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTOS 5
#define MAX_NOMBRE 50

/* Una misma posicion corresponde al mismo producto en todos los arreglos. */
char nombres[MAX_PRODUCTOS][MAX_NOMBRE + 1];
int cantidades[MAX_PRODUCTOS];
double tiempos[MAX_PRODUCTOS];
double recursos[MAX_PRODUCTOS];
int cantidadProductos = 0;
double tiempoDisponible = 0;
double recursosDisponibles = 0;
int limitesIngresados = 0;
char entrada[256];

/* Lee un nombre con espacios y valida su longitud. */
void leerTexto(int maximo) {
    int lectura, longitud, valido, caracter, inicio, i;

    do {
        valido = 1;
        entrada[0] = '\0';
        lectura = scanf("%255[^\n]", entrada);
        if (lectura == EOF) {
            printf("\nFin de la entrada.\n");
            exit(0);
        }
        caracter = getchar();
        if (caracter != '\n' && caracter != EOF) {
            valido = 0;
            while (caracter != '\n' && caracter != EOF) {
                caracter = getchar();
            }
        }
        longitud = strlen(entrada);

        /* Quita espacios al principio y al final. */
        while (longitud > 0 && (entrada[longitud - 1] == ' ' ||
               entrada[longitud - 1] == '\t' || entrada[longitud - 1] == '\r')) {
            longitud--;
            entrada[longitud] = '\0';
        }
        inicio = 0;
        while (entrada[inicio] == ' ' || entrada[inicio] == '\t') {
            inicio++;
        }
        if (inicio > 0) {
            for (i = 0; i <= longitud - inicio; i++) {
                entrada[i] = entrada[i + inicio];
            }
            longitud = longitud - inicio;
        }
        if (valido == 0 || longitud == 0 || longitud > maximo) {
            printf("Ingrese entre 1 y %d caracteres: ", maximo);
            valido = 0;
        }
    } while (valido == 0);
}

/* double se lee con %lf; permite trabajar con valores decimales. */
double leerNumero(double minimo, double maximo) {
    double valor;
    int lectura, valido, caracter;

    do {
        lectura = scanf("%lf", &valor);
        if (lectura == EOF) {
            printf("\nFin de la entrada.\n");
            exit(0);
        }
        valido = 1;
        if (lectura != 1) {
            valido = 0;
        }
        /* Limpia la linea y rechaza letras u otros datos sobrantes. */
        caracter = getchar();
        while (caracter != '\n' && caracter != EOF) {
            if (caracter != ' ' && caracter != '\t' && caracter != '\r') {
                valido = 0;
            }
            caracter = getchar();
        }
        if (valido == 1) {
            if (!(valor >= minimo && valor <= maximo)) {
                valido = 0;
            }
        }
        if (valido == 0) {
            printf("Dato invalido. Ingrese un numero entre %.2f y %.2f: ",
                   minimo, maximo);
        }
    } while (valido == 0);
    return valor;
}

int leerEntero(int minimo, int maximo) {
    double valor;

    do {
        valor = leerNumero(minimo, maximo);
        if (valor != (int)valor) {
            printf("Ingrese un numero entero: ");
        }
    } while (valor != (int)valor);

    return (int)valor;
}

/* Comparacion propia: ignora mayusculas de A a Z. */
int nombresIguales(char primero[], char segundo[]) {
    int i;
    char a, b;

    i = 0;
    do {
        a = primero[i];
        b = segundo[i];
        if (a >= 'A' && a <= 'Z') a = a + ('a' - 'A');
        if (b >= 'A' && b <= 'Z') b = b + ('a' - 'A');
        if (a != b) return 0;
        i++;
    } while (a != '\0');

    return 1;
}

/* Busqueda secuencial propia. No necesita ordenar los productos. */
int buscarPosicion(char nombre[]) {
    int i;

    for (i = 0; i < cantidadProductos; i++) {
        if (nombresIguales(nombres[i], nombre)) {
            return i;
        }
    }
    return -1;
}

void mostrarProducto(int posicion) {
    printf("\nProducto: %s\n", nombres[posicion]);
    printf("Cantidad demandada: %d\n", cantidades[posicion]);
    printf("Tiempo por unidad: %.2f min\n", tiempos[posicion]);
    printf("Recurso por unidad: %.2f u\n", recursos[posicion]);
}

void registrarProducto(void) {
    int posicion;

    if (cantidadProductos == MAX_PRODUCTOS) {
        printf("\nYa existen cinco productos. No se pueden agregar mas.\n");
        return;
    }

    do {
        printf("\nNombre del producto (maximo 50 caracteres): ");
        leerTexto(MAX_NOMBRE);
        posicion = buscarPosicion(entrada);
        if (posicion != -1) {
            printf("Ese nombre ya existe. Ingrese otro.\n");
        }
    } while (posicion != -1);
    strcpy(nombres[cantidadProductos], entrada);

    printf("Cantidad demandada (0 a 10000): ");
    cantidades[cantidadProductos] = leerEntero(0, 10000);
    printf("Tiempo por unidad en minutos (use punto decimal): ");
    tiempos[cantidadProductos] = leerNumero(0.01, 10000);
    printf("Recurso por unidad (use punto decimal): ");
    recursos[cantidadProductos] = leerNumero(0.01, 10000);

    cantidadProductos++;
    printf("Producto registrado. Total: %d de 5.\n", cantidadProductos);
}

void listarProductos(void) {
    int i;

    if (cantidadProductos == 0) {
        printf("\nNo hay productos registrados.\n");
        return;
    }
    for (i = 0; i < cantidadProductos; i++) {
        mostrarProducto(i);
    }
    printf("\nTotal de productos: %d de 5.\n", cantidadProductos);
}

void buscarProducto(void) {
    int posicion;

    if (cantidadProductos == 0) {
        printf("\nNo hay productos registrados.\n");
        return;
    }
    printf("\nNombre completo del producto: ");
    leerTexto(MAX_NOMBRE);
    posicion = buscarPosicion(entrada);
    if (posicion == -1) {
        printf("Producto no encontrado.\n");
    } else {
        mostrarProducto(posicion);
    }
}

void editarProducto(void) {
    int posicion, opcion, repetido;

    if (cantidadProductos == 0) {
        printf("\nNo hay productos registrados.\n");
        return;
    }
    printf("\nNombre del producto que desea editar: ");
    leerTexto(MAX_NOMBRE);
    posicion = buscarPosicion(entrada);
    if (posicion == -1) {
        printf("Producto no encontrado.\n");
        return;
    }

    do {
        mostrarProducto(posicion);
        printf("\n1. Nombre\n2. Cantidad\n3. Tiempo por unidad\n");
        printf("4. Recurso por unidad\n0. Volver\nDato que desea editar: ");
        opcion = leerEntero(0, 4);
        switch (opcion) {
            case 1:
                do {
                    printf("Nuevo nombre: ");
                    leerTexto(MAX_NOMBRE);
                    repetido = buscarPosicion(entrada);
                    if (repetido != -1 && repetido != posicion) {
                        printf("Ese nombre pertenece a otro producto.\n");
                    }
                } while (repetido != -1 && repetido != posicion);
                strcpy(nombres[posicion], entrada);
                break;
            case 2:
                printf("Nueva cantidad: ");
                cantidades[posicion] = leerEntero(0, 10000);
                break;
            case 3:
                printf("Nuevo tiempo por unidad en minutos: ");
                tiempos[posicion] = leerNumero(0.01, 10000);
                break;
            case 4:
                printf("Nuevo recurso por unidad: ");
                recursos[posicion] = leerNumero(0.01, 10000);
                break;
        }
        if (opcion != 0) printf("Dato actualizado.\n");
    } while (opcion != 0);
}

void eliminarProducto(void) {
    int posicion, confirmar, i;

    if (cantidadProductos == 0) {
        printf("\nNo hay productos registrados.\n");
        return;
    }
    printf("\nNombre del producto que desea eliminar: ");
    leerTexto(MAX_NOMBRE);
    posicion = buscarPosicion(entrada);
    if (posicion == -1) {
        printf("Producto no encontrado.\n");
        return;
    }
    mostrarProducto(posicion);
    printf("Confirmar eliminacion (1 = si, 0 = no): ");
    confirmar = leerEntero(0, 1);
    if (confirmar == 0) {
        printf("Eliminacion cancelada.\n");
        return;
    }

    for (i = posicion; i < cantidadProductos - 1; i++) {
        strcpy(nombres[i], nombres[i + 1]);
        cantidades[i] = cantidades[i + 1];
        tiempos[i] = tiempos[i + 1];
        recursos[i] = recursos[i + 1];
    }
    cantidadProductos--;
    printf("Producto eliminado. Total: %d de 5.\n", cantidadProductos);
}

void ingresarDisponibilidad(void) {
    printf("\nTiempo disponible en minutos: ");
    tiempoDisponible = leerNumero(0, 1000000000.0);
    printf("Recursos disponibles en unidades: ");
    recursosDisponibles = leerNumero(0, 1000000000.0);
    limitesIngresados = 1;
    printf("Disponibilidad actualizada.\n");
}

/* Dos parametros de salida para devolver ambos acumuladores. */
void calcularTotales(double *tiempoTotal, double *recursoTotal) {
    int i;

    *tiempoTotal = 0;
    *recursoTotal = 0;
    for (i = 0; i < cantidadProductos; i++) {
        *tiempoTotal += cantidades[i] * tiempos[i];
        *recursoTotal += cantidades[i] * recursos[i];
    }
}

void evaluarProduccion(void) {
    double tiempoTotal, recursoTotal, sobrante;
    int cumpleTiempo, cumpleRecursos;

    if (cantidadProductos == 0) {
        printf("\nNo hay productos registrados.\n");
        return;
    }
    if (limitesIngresados == 0) {
        printf("\nPrimero ingrese la disponibilidad con la opcion 6.\n");
        return;
    }
    calcularTotales(&tiempoTotal, &recursoTotal);

    /* Margen pequeno para el redondeo de los decimales. */
    if (tiempoTotal <= tiempoDisponible + 0.000001) {
        cumpleTiempo = 1;
    } else {
        cumpleTiempo = 0;
    }
    if (recursoTotal <= recursosDisponibles + 0.000001) {
        cumpleRecursos = 1;
    } else {
        cumpleRecursos = 0;
    }

    printf("\n===== RESULTADO DEL PLAN =====\n");
    printf("Productos evaluados: %d de 5\n", cantidadProductos);
    if (cantidadProductos < MAX_PRODUCTOS) {
        printf("PLAN PARCIAL: solo incluye los productos registrados.\n");
    }
    printf("Tiempo requerido: %.2f min\n", tiempoTotal);
    printf("Tiempo disponible: %.2f min\n", tiempoDisponible);
    printf("Recursos requeridos: %.2f u\n", recursoTotal);
    printf("Recursos disponibles: %.2f u\n", recursosDisponibles);

    if (cumpleTiempo && cumpleRecursos) {
        printf("SI se puede cumplir la demanda registrada.\n");
    } else {
        printf("NO se puede cumplir la demanda registrada.\n");
    }
    if (cumpleTiempo) {
        sobrante = tiempoDisponible - tiempoTotal;
        if (sobrante < 0) {
            sobrante = 0;
        }
        printf("Tiempo sobrante: %.2f min\n", sobrante);
    } else {
        printf("Tiempo faltante: %.2f min\n", tiempoTotal - tiempoDisponible);
    }
    if (cumpleRecursos) {
        sobrante = recursosDisponibles - recursoTotal;
        if (sobrante < 0) {
            sobrante = 0;
        }
        printf("Recursos sobrantes: %.2f u\n", sobrante);
    } else {
        printf("Recursos faltantes: %.2f u\n", recursoTotal - recursosDisponibles);
    }
}

int main(void) {
    int opcion;

    printf("CONTROL DE PRODUCCION - COMPONENTES ELECTRONICOS\n");
    printf("Carlos Fuertes y Kevin Tinesaray\n");
    do {
        printf("\n===== MENU PRINCIPAL =====\n");
        printf("1. Registrar producto\n2. Listar productos\n3. Buscar producto\n");
        printf("4. Editar producto\n5. Eliminar producto\n");
        printf("6. Ingresar o editar disponibilidad\n7. Evaluar produccion\n0. Salir\n");
        printf("Opcion: ");
        opcion = leerEntero(0, 7);
        switch (opcion) {
            case 1: registrarProducto(); break;
            case 2: listarProductos(); break;
            case 3: buscarProducto(); break;
            case 4: editarProducto(); break;
            case 5: eliminarProducto(); break;
            case 6: ingresarDisponibilidad(); break;
            case 7: evaluarProduccion(); break;
            case 0: printf("Programa finalizado.\n"); break;
        }
    } while (opcion != 0);
    return 0;
}
