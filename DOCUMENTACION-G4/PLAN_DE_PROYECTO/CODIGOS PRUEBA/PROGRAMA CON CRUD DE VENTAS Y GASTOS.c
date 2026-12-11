#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <direct.h>

#define CARPETA "TIENDA_REGISTROS"
#define ARCHIVO "TIENDA_REGISTROS/REGISTRO TIENDA.txt"

void crearCarpeta(void);
void limpiarBuffer(void);
void guardarVenta(char producto[], int cantidad, float subtotal);
void guardarGasto(float gasto);
void guardarResumen(float venta, float gastos, float ganancia);

int main()
{
    int opcion, codigo, cantidad, i;
    float gasto, subtotal;
    float ventaTotal = 0;     // REQ004
    float gastosTotal = 0;    // REQ005
    float ganancia;           // REQ006

    char *productos[14] = {
        "Papas", "Galletas", "Gomitas", "Chicles",
        "Chupetes", "Chifles", "Doritos", "Cheetos",
        "Agua", "Refrescos", "Arroz", "Azucar",
        "Leche", "Aceite"
    };

    // REQ002: precio fijo por producto (mismo orden que los codigos 1 a 14)
    float precios[14] = {
        0.50, 0.35, 0.25, 0.10,
        0.15, 0.60, 0.75, 0.75,
        0.60, 1.00, 1.20, 1.10,
        1.00, 2.50
    };

    // REQ001: cantidades vendidas por producto
    int vendidos[14] = {0};

    crearCarpeta();

    do
    {
        printf("\n===== TIENDA DE ABARROTES =====\n");
        printf("1. Registrar venta\n");
        printf("2. Registrar gasto a proveedor\n");
        printf("3. Ver resumen del dia\n");
        printf("0. Salir\n");
        printf("Seleccione una opcion: ");

        if (scanf("%d", &opcion) != 1)
        {
            printf("Error: debe ingresar un numero.\n");
            return 0;
        }
        limpiarBuffer();

        switch (opcion)
        {
            case 1:
                // ---------- REQ001: registrar producto y cantidad ----------
                printf("\nCODIGOS DE PRODUCTOS\n");

                for (i = 0; i < 14; i++)
                {
                    printf("%d. %s - $%.2f\n", i + 1, productos[i], precios[i]);
                }

                printf("\nIngrese el codigo del producto: ");

                if (scanf("%d", &codigo) != 1)
                {
                    printf("Error: debe ingresar un numero.\n");
                    return 0;
                }
                limpiarBuffer();

                if (codigo < 1 || codigo > 14)
                {
                    printf("Error: el producto no existe.\n");
                    break;
                }

                printf("Producto seleccionado: %s\n", productos[codigo - 1]);
                printf("Ingrese la cantidad vendida: ");

                if (scanf("%d", &cantidad) != 1)
                {
                    printf("Error: debe ingresar un numero.\n");
                    return 0;
                }
                limpiarBuffer();

                while (cantidad <= 0)
                {
                    printf("Error: la cantidad debe ser mayor a cero.\n");
                    printf("Ingrese nuevamente la cantidad: ");

                    if (scanf("%d", &cantidad) != 1)
                    {
                        printf("Error: debe ingresar un numero.\n");
                        return 0;
                    }
                    limpiarBuffer();
                }

                // ---------- REQ003: subtotal ----------
                subtotal = cantidad * precios[codigo - 1];

                // ---------- REQ004: acumular venta total ----------
                ventaTotal += subtotal;
                vendidos[codigo - 1] += cantidad;

                // ---------- Guardar la venta en el archivo .txt ----------
                guardarVenta(productos[codigo - 1], cantidad, subtotal);

                printf("Subtotal: $%.2f\n", subtotal);
                printf("Producto registrado correctamente.\n");
                break;

            case 2:
                // ---------- REQ005: registrar gasto ----------
                printf("Ingrese el valor del gasto: $");

                if (scanf("%f", &gasto) != 1)
                {
                    printf("Error: debe ingresar un numero.\n");
                    return 0;
                }
                limpiarBuffer();

                if (gasto <= 0)
                {
                    printf("Error: el gasto debe ser mayor a cero.\n");
                }
                else
                {
                    gastosTotal += gasto;

                    // ---------- Guardar el gasto en el archivo .txt ----------
                    guardarGasto(gasto);

                    printf("Gasto registrado correctamente.\n");
                }
                break;

            case 3:
                // ---------- Resumen del dia ----------
                printf("\nRESUMEN DEL DIA\n");

                for (i = 0; i < 14; i++)
                {
                    if (vendidos[i] > 0)
                    {
                        printf("%s: %d unidades\n", productos[i], vendidos[i]);
                    }
                }

                // ---------- REQ006: ganancia ----------
                ganancia = ventaTotal - gastosTotal;

                printf("\nVenta total:  $%.2f\n", ventaTotal);
                printf("Gastos:       $%.2f\n", gastosTotal);
                printf("GANANCIA TOTAL DEL DIA: $%.2f\n", ganancia);

                // ---------- Guardar el resumen en el archivo .txt ----------
                guardarResumen(ventaTotal, gastosTotal, ganancia);
                break;

            case 0:
                printf("Programa finalizado.\n");
                break;

            default:
                printf("Error: opcion no valida.\n");
        }
    }
    while (opcion != 0);

    return 0;
}

void crearCarpeta(void)
{
    _mkdir(CARPETA);
}

void limpiarBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

void guardarVenta(char producto[], int cantidad, float subtotal)
{
    FILE *archivo;

    archivo = fopen(ARCHIVO, "a");

    if (archivo == NULL)
    {
        printf("ERROR: No se pudo abrir el archivo.\n");
        return;
    }

    fprintf(archivo, "VENTA|%s|%d|%.2f\n", producto, cantidad, subtotal);

    fclose(archivo);
}

void guardarGasto(float gasto)
{
    FILE *archivo;

    archivo = fopen(ARCHIVO, "a");

    if (archivo == NULL)
    {
        printf("ERROR: No se pudo abrir el archivo.\n");
        return;
    }

    fprintf(archivo, "GASTO|%.2f\n", gasto);

    fclose(archivo);
}

void guardarResumen(float venta, float gastos, float ganancia)
{
    FILE *archivo;

    archivo = fopen(ARCHIVO, "a");

    if (archivo == NULL)
    {
        printf("ERROR: No se pudo abrir el archivo.\n");
        return;
    }

    fprintf(archivo, "RESUMEN|%.2f|%.2f|%.2f\n", venta, gastos, ganancia);

    fclose(archivo);
}
