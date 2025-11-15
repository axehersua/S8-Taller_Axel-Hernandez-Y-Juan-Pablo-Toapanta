//Axel Hernandez y Juan Pablo Toapanta
#include <stdio.h>
#include <string.h>

#define MAX 5
#define MAX_NOMBRE 50

// =============== FUNCIÓN DE BÚSQUEDA =================

int buscarProducto(char nombres[][MAX_NOMBRE], int cantidadProductos, char buscado[]) {
    for (int i = 0; i < cantidadProductos; i++) {
        if (strcmp(nombres[i], buscado) == 0) {
            return i;
        }
    }
    return -1;
}
int main() {
    // ------------- DECLARACIÓN DE ARREGLOS ---------------

    char nombres[MAX][MAX_NOMBRE];
    int demanda[MAX];
    float tiempoUnitario[MAX];
    float recursosUnitarios[MAX];
    int cantidadProductos = 0;

    float tiempoDisponible, recursosDisponibles;
    int opcion;

    // =================== MENÚ PRINCIPAL ===================

    do {
        printf("\n====== SISTEMA SOP-CE ======\n");
        printf("1. Ingresar un producto\n");
        printf("2. Editar un producto\n");
        printf("3. Eliminar un producto\n");
        printf("4. Calcular tiempo total requerido\n");
        printf("5. Calcular recursos totales\n");
        printf("6. Verificar si la demanda puede cumplirse\n");
        printf("7. Mostrar todos los productos\n");
        printf("0. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);
        getchar();

        // =============== 1. INGRESAR PRODUCTO =================

        if (opcion == 1) {

            if (cantidadProductos >= MAX) {
                printf("\nNo se pueden ingresar mas productos.\n");
            } else {

                printf("\nIngrese el nombre del producto: ");
                fgets(nombres[cantidadProductos], MAX_NOMBRE, stdin);
                nombres[cantidadProductos][strcspn(nombres[cantidadProductos], "\n")] = 0;

                printf("Ingrese la demanda: ");
                scanf("%d", &demanda[cantidadProductos]);

                printf("Ingrese el tiempo unitario de fabricacion: ");
                scanf("%f", &tiempoUnitario[cantidadProductos]);

                printf("Ingrese los recursos unitarios requeridos: ");
                scanf("%f", &recursosUnitarios[cantidadProductos]);

                cantidadProductos++;
                printf("\nProducto ingresado correctamente.\n");
            }
        }

        // ================== 2. EDITAR PRODUCTO ================

        else if (opcion == 2) {

            char buscado[MAX_NOMBRE];
            printf("\nIngrese el nombre del producto a editar: ");
            fgets(buscado, MAX_NOMBRE, stdin);
            buscado[strcspn(buscado, "\n")] = 0;

            int pos = buscarProducto(nombres, cantidadProductos, buscado);

            if (pos == -1) {
                printf("\nProducto no encontrado.\n");
            } else {

                printf("\nNuevo nombre: ");
                fgets(nombres[pos], MAX_NOMBRE, stdin);
                nombres[pos][strcspn(nombres[pos], "\n")] = 0;

                printf("Nueva demanda: ");
                scanf("%d", &demanda[pos]);

                printf("Nuevo tiempo unitario: ");
                scanf("%f", &tiempoUnitario[pos]);

                printf("Nuevos recursos unitarios: ");
                scanf("%f", &recursosUnitarios[pos]);

                printf("\nEl producto ha sido editado correctamente.\n");
                getchar();
            }
        }

        // ================ 3. ELIMINAR PRODUCTO ================
  
        else if (opcion == 3) {

            char buscado[MAX_NOMBRE];
            printf("\nIngrese el nombre del producto a eliminar: ");
            fgets(buscado, MAX_NOMBRE, stdin);
            buscado[strcspn(buscado, "\n")] = 0;

            int pos = buscarProducto(nombres, cantidadProductos, buscado);

            if (pos == -1) {
                printf("\nProducto no encontrado.\n");
            } else {

                for (int i = pos; i < cantidadProductos - 1; i++) {
                    strcpy(nombres[i], nombres[i + 1]);
                    demanda[i] = demanda[i + 1];
                    tiempoUnitario[i] = tiempoUnitario[i + 1];
                    recursosUnitarios[i] = recursosUnitarios[i + 1];
                }

                cantidadProductos--;
                printf("\nEl producto ha sido eliminado correctamente.\n");
            }
        }

        // =========== 4. CALCULAR TIEMPO TOTAL =================
      
        else if (opcion == 4) {

            float tiempoTotal = 0;
            for (int i = 0; i < cantidadProductos; i++) {
                tiempoTotal += demanda[i] * tiempoUnitario[i];
            }

            printf("\nTiempo total requerido: %.2f\n", tiempoTotal);
        }
 
        // =========== 5. CALCULAR RECURSOS TOTALES =============

        else if (opcion == 5) {

            float recursosTotales = 0;
            for (int i = 0; i < cantidadProductos; i++) {
                recursosTotales += demanda[i] * recursosUnitarios[i];
            }

            printf("\nRecursos totales requeridos: %.2f\n", recursosTotales);
        }


        // ========== 6. VERIFICAR CUMPLIMIENTO DE DEMANDA ======

        else if (opcion == 6) {

            printf("\nIngrese el tiempo disponible: ");
            scanf("%f", &tiempoDisponible);

            printf("Ingrese los recursos disponibles: ");
            scanf("%f", &recursosDisponibles);

            float tiempoTotal = 0, recursosTotales = 0;

            for (int i = 0; i < cantidadProductos; i++) {
                tiempoTotal += demanda[i] * tiempoUnitario[i];
                recursosTotales += demanda[i] * recursosUnitarios[i];
            }

            if (tiempoTotal <= tiempoDisponible && recursosTotales <= recursosDisponibles) {
                printf("\nLa fabrica SI puede cumplir con la demanda.\n");
            } else {
                printf("\nLo sentimos , La fabrica NO puede cumplir con la demanda.\n");
            } 
        }

        // =============== 7. MOSTRAR PRODUCTOS =================
       
        else if (opcion == 7) {

            printf("\n--- LISTA DE PRODUCTOS ---\n");
            for (int i = 0; i < cantidadProductos; i++) {
                printf("%d) %s - Demanda: %d - TiempoU: %.2f - RecursosU: %.2f\n",
                       i + 1, nombres[i], demanda[i], tiempoUnitario[i], recursosUnitarios[i]);
            }
        }

    } while (opcion != 0);

    
    // ==================== SALIDA FINAL ====================

    printf("\nSaliendo del sistema...\n");
    return 0;
}
