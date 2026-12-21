#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <direct.h>

const int NUM_PRODUCTOS = 14;
const int MAX_GASTOS = 50;
const int TAM_BUFFER = 100;
const int TAM_LINEA = 300;
const char CARPETA_VENTAS[] = "venta total";
const char ARCHIVO_VENTAS[] = "venta total/venta_total.txt";
const char ARCHIVO_TEMPORAL[] = "venta total/temporal.txt";


typedef struct {
    int codigo;
    char nombre[30];
    float precio;
    float costo;
    int cantVendida;
    float subtotal;
} Producto;

typedef struct {
    char proveedor[30];
    float monto;
} Gasto;

void mostrarBienvenida(void);
void crearCarpeta(void);
void limpiarBuffer(void);
void leerLinea(char destino[], int tam);
int leerEntero(const char mensaje[]);
float leerReal(const char mensaje[]);
void leerCadena(const char mensaje[], char destino[], int tam);
void cargarCatalogo(Producto p[], int n);
void mostrarCatalogo(const Producto p[], int n);
void registrarVenta(Producto p[], int n);
void registrarGasto(Gasto g[], int *numGastos, int maxGastos);
float calcularVentaTotal(const Producto p[], int n);
float calcularGastoTotal(const Gasto g[], int n);
void guardarResumenTXT(const Producto p[], int nProd, const Gasto g[], int numGastos,
                       float ventaTotal, float gastoTotal, float ganancia);
void mostrarResumen(const Producto p[], int nProd, const Gasto g[], int numGastos);
void mostrarMenu(void);

int main(void)
{
    Producto productos[14];
    Gasto gastos[50];
    int numGastos = 0;
    int opcion;

    crearCarpeta();
    mostrarBienvenida();
    cargarCatalogo(productos, NUM_PRODUCTOS);

    do
    {
        mostrarMenu();
        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion)
        {
            case 1:
                registrarVenta(productos, NUM_PRODUCTOS);
                break;
            case 2:
                registrarGasto(gastos, &numGastos, MAX_GASTOS);
                break;
            case 3:
                mostrarCatalogo(productos, NUM_PRODUCTOS);
                break;
            case 4:
                mostrarResumen(productos, NUM_PRODUCTOS, gastos, numGastos);
                break;
            case 0:
                mostrarResumen(productos, NUM_PRODUCTOS, gastos, numGastos);
                printf("\nCierre de jornada - Grupo 4 ESPE. Hasta manana.\n");
                break;
            default:
                printf("\nERROR: Opcion invalida.\n");
        }
    } while (opcion != 0);

    return 0;
}

void mostrarBienvenida(void)
{
    printf("\n******************\n");
    printf("   BIENVENIDOS AL PROGRAMA DE CONTROL DE TIENDA\n");
    printf("    Grupo 4 - Primer Semestre - ESPE\n");
    printf("******************\n");
}

void crearCarpeta(void)
{
    _mkdir(CARPETA_VENTAS);
}

void limpiarBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

void leerLinea(char destino[], int tam)
{
    if (fgets(destino, tam, stdin) == NULL)
    {
        destino[0] = '\0';
        return;
    }
    if (strchr(destino, '\n') == NULL)
    {
        limpiarBuffer();
    }
    destino[strcspn(destino, "\n")] = '\0';
}

int leerEntero(const char mensaje[])
{
    char buffer[100];
    int valor;
    char extra;

    while (1)
    {
        printf("%s", mensaje);
        leerLinea(buffer, sizeof(buffer));
        if (sscanf(buffer, "%d %c", &valor, &extra) == 1)
        {
            return valor;
        }
        printf("ERROR: Ingrese un numero entero valido.\n");
    }
}

float leerReal(const char mensaje[])
{
    char buffer[100];
    float valor;
    char extra;

    while (1)
    {
        printf("%s", mensaje);
        leerLinea(buffer, sizeof(buffer));
        if (sscanf(buffer, "%f %c", &valor, &extra) == 1)
        {
            return valor;
        }
        printf("ERROR: Ingrese un numero valido.\n");
    }
}

void leerCadena(const char mensaje[], char destino[], int tam)
{
    do
    {
        printf("%s", mensaje);
        leerLinea(destino, tam);
        if (strlen(destino) == 0)
        {
            printf("ERROR: No puede estar vacio.\n");
        }
    } while (strlen(destino) == 0);
}

void cargarCatalogo(Producto p[], int n)
{
    const char *nombres[14] = {
        "Arroz 1kg", "Azucar 1kg", "Aceite 1L", "Leche 1L", "Pan (funda)",
        "Huevos (cubeta)", "Fideos 400g", "Atun (lata)", "Sal 1kg", "Harina 1kg",
        "Gaseosa 1.5L", "Galletas", "Jabon", "Papel higienico"
    };
    const float precios[14] = {
        1.20f, 1.10f, 2.50f, 1.05f, 1.80f, 4.50f, 0.95f,
        1.40f, 0.80f, 1.00f, 1.75f, 0.60f, 0.70f, 2.20f
    };
    const float costos[14] = {
        0.95f, 0.85f, 2.00f, 0.80f, 1.40f, 3.80f, 0.70f,
        1.10f, 0.55f, 0.75f, 1.35f, 0.40f, 0.50f, 1.80f
    };
    int i;

    for (i = 0; i < n; i++)
    {
        p[i].codigo = i + 1;
        strcpy(p[i].nombre, nombres[i]);
        p[i].precio = precios[i];
        p[i].costo = costos[i];
        p[i].cantVendida = 0;
        p[i].subtotal = 0.0f;
    }
}

void mostrarCatalogo(const Producto p[], int n)
{
    int i;
    printf("\n%-8s %-20s %10s\n", "CODIGO", "PRODUCTO", "PRECIO");
    printf("----------------------------------------\n");
    for (i = 0; i < n; i++)
    {
        printf("%-8d %-20s %10.2f\n", p[i].codigo, p[i].nombre, p[i].precio);
    }
}

void registrarVenta(Producto p[], int n)
{
    int codigo;
    int cantidad;
    Producto *prod;

    mostrarCatalogo(p, n);
    do
    {
        codigo = leerEntero("\nCodigo del producto (1-14): ");
        if (codigo < 1 || codigo > n)
        {
            printf("ERROR: Codigo inexistente.\n");
        }
    } while (codigo < 1 || codigo > n);

    do
    {
        cantidad = leerEntero("Cantidad vendida: ");
        if (cantidad <= 0)
        {
            printf("ERROR: La cantidad debe ser mayor a cero.\n");
        }
    } while (cantidad <= 0);

    prod = &p[codigo - 1];
    prod->cantVendida += cantidad;
    prod->subtotal = prod->cantVendida * prod->precio;

    printf("Registrado: %d x %s = $%.2f\n",
           cantidad, prod->nombre, cantidad * prod->precio);
}

void registrarGasto(Gasto g[], int *numGastos, int maxGastos)
{
    float monto;

    if (*numGastos >= maxGastos)
    {
        printf("ERROR: Lista de gastos llena.\n");
        return;
    }

    leerCadena("Nombre del proveedor: ", g[*numGastos].proveedor, 30);
    do
    {
        monto = leerReal("Monto pagado: $");
        if (monto <= 0.0f)
        {
            printf("ERROR: El monto debe ser mayor a cero.\n");
        }
    } while (monto <= 0.0f);

    g[*numGastos].monto = monto;
    (*numGastos)++;
    printf("Gasto registrado.\n");
}

float calcularVentaTotal(const Producto p[], int n)
{
    float total = 0.0f;
    int i;
    for (i = 0; i < n; i++)
    {
        total += p[i].subtotal;
    }
    return total;
}

float calcularGastoTotal(const Gasto g[], int n)
{
    float total = 0.0f;
    int i;
    for (i = 0; i < n; i++)
    {
        total += g[i].monto;
    }
    return total;
}

void guardarResumenTXT(const Producto p[], int nProd, const Gasto g[], int numGastos,
                       float ventaTotal, float gastoTotal, float ganancia)
{
    FILE *archivo;
    int i;

    crearCarpeta();
    archivo = fopen(ARCHIVO_VENTAS, "w");
    if (archivo == NULL)
    {
        printf("\nPROBLEMAS EN LA APERTURA DEL ARCHIVO\n");
        return;
    }

    fprintf(archivo, "============================================================\n");
    fprintf(archivo, "   PROGRAMA DE CONTROL DE TIENDA - GRUPO 4 (1ER SEM. ESPE)\n");
    fprintf(archivo, "============================================================\n");
    fprintf(archivo, "================ RESUMEN DEL DIA ================\n");
    fprintf(archivo, "%-4s %-18s %5s %10s %12s\n", "COD", "PRODUCTO", "CANT", "SUBTOTAL", "MARGEN");
    fprintf(archivo, "-------------------------------------------------\n");

    for (i = 0; i < nProd; i++)
    {
        if (p[i].cantVendida > 0)
        {
            float margen = p[i].subtotal - p[i].costo * p[i].cantVendida;
            fprintf(archivo, "%-4d %-18s %5d %10.2f %12.2f\n",
                    p[i].codigo, p[i].nombre, p[i].cantVendida, p[i].subtotal, margen);
        }
    }

    fprintf(archivo, "\nGastos a proveedores:\n");
    if (numGastos == 0)
    {
        fprintf(archivo, "  (ninguno)\n");
    }
    for (i = 0; i < numGastos; i++)
    {
        fprintf(archivo, "  - %-20s $%.2f\n", g[i].proveedor, g[i].monto);
    }

    fprintf(archivo, "\nVenta total del dia : $%.2f\n", ventaTotal);
    fprintf(archivo, "Gastos proveedores  : $%.2f\n", gastoTotal);
    if (ganancia >= 0.0f)
    {
        fprintf(archivo, "GANANCIA TOTAL      : $%.2f\n", ganancia);
    }
    else
    {
        fprintf(archivo, "PERDIDA TOTAL       : -$%.2f\n", -ganancia);
    }
    fprintf(archivo, "=================================================\n");

    fclose(archivo);
    printf("Resumen guardado en '%s'.\n", ARCHIVO_VENTAS);
}

void mostrarResumen(const Producto p[], int nProd, const Gasto g[], int numGastos)
{
    float ventaTotal = calcularVentaTotal(p, nProd);
    float gastoTotal = calcularGastoTotal(g, numGastos);
    float ganancia = ventaTotal - gastoTotal;
    int i;

    printf("\n================ RESUMEN DEL DIA ================\n");
    printf("%-4s %-18s %5s %10s %12s\n", "COD", "PRODUCTO", "CANT", "SUBTOTAL", "MARGEN");
    printf("-------------------------------------------------\n");

    for (i = 0; i < nProd; i++)
    {
        if (p[i].cantVendida > 0)
        {
            float margen = p[i].subtotal - p[i].costo * p[i].cantVendida;
            printf("%-4d %-18s %5d %10.2f %12.2f\n",
                   p[i].codigo, p[i].nombre, p[i].cantVendida, p[i].subtotal, margen);
        }
    }

    printf("\nGastos a proveedores:\n");
    if (numGastos == 0)
    {
        printf("  (ninguno)\n");
    }
    for (i = 0; i < numGastos; i++)
    {
        printf("  - %-20s $%.2f\n", g[i].proveedor, g[i].monto);
    }

    printf("\nVenta total del dia : $%.2f\n", ventaTotal);
    printf("Gastos proveedores  : $%.2f\n", gastoTotal);
    if (ganancia >= 0.0f)
    {
        printf("GANANCIA TOTAL      : $%.2f\n", ganancia);
    }
    else
    {
        printf("PERDIDA TOTAL       : -$%.2f\n", -ganancia);
    }
    printf("=================================================\n");

    guardarResumenTXT(p, nProd, g, numGastos, ventaTotal, gastoTotal, ganancia);
}

void mostrarMenu(void)
{
    printf("\n****************\n");
    printf("     TIENDA MINORISTA - GRUPO 4 (ESPE)\n");
    printf("**************\n");
    printf("1. Registrar venta\n");
    printf("2. Registrar gasto a proveedor\n");
    printf("3. Ver catalogo\n");
    printf("4. Resumen y ganancia del dia\n");
    printf("0. Salir\n");
}
