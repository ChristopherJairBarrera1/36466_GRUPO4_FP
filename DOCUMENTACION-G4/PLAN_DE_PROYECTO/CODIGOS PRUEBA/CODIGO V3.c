#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define NUM_PRODUCTOS 14
#define MAX_GASTOS 50

// Estructuras
typedef struct {
    int   codigo;          /* 1 a 14 */
    char  nombre[30];
    float precio;          /* precio de venta fijo */
    float costo;           /* costo unitario (para margen por producto) */
    int   cantVendida;     /* acumulado del dia */
    float subtotal;        /* cantVendida * precio */
} Producto;

typedef struct {
    char  proveedor[30];
    float monto;
} Gasto;

// Lectura segura
int leerEntero(const char *mensaje) {
    char buffer[50], *fin;
    long valor;
    while (1) {
        printf("%s", mensaje);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) return 0;
        valor = strtol(buffer, &fin, 10);
        if (fin != buffer && (*fin == '\n' || *fin == '\0')) return (int)valor;
        printf("  Error: ingrese un numero entero valido.\n");
    }
}

float leerReal(const char *mensaje) {
    char buffer[50], *fin;
    float valor;
    while (1) {
        printf("%s", mensaje);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) return 0;
        valor = strtof(buffer, &fin);
        if (fin != buffer && (*fin == '\n' || *fin == '\0')) return valor;
        printf("  Error: ingrese un numero valido.\n");
    }
}

void leerCadena(const char *mensaje, char *destino, int tam) {
    do {
        printf("%s", mensaje);
        if (fgets(destino, tam, stdin) == NULL) destino[0] = '\0';
        destino[strcspn(destino, "\n")] = '\0';
        if (strlen(destino) == 0) printf("  Error: no puede estar vacio.\n");
    } while (strlen(destino) == 0);
}

// Catalogo
void cargarCatalogo(Producto p[]) {
    const char *nombres[NUM_PRODUCTOS] = {
        "Arroz 1kg", "Azucar 1kg", "Aceite 1L", "Leche 1L", "Pan (funda)",
        "Huevos (cubeta)", "Fideos 400g", "Atun (lata)", "Sal 1kg", "Harina 1kg",
        "Gaseosa 1.5L", "Galletas", "Jabon", "Papel higienico"
    };
    float precios[NUM_PRODUCTOS] = {
        1.20, 1.10, 2.50, 1.05, 1.80, 4.50, 0.95, 1.40, 0.80, 1.00, 1.75, 0.60, 0.70, 2.20
    };
    float costos[NUM_PRODUCTOS] = {
        0.95, 0.85, 2.00, 0.80, 1.40, 3.80, 0.70, 1.10, 0.55, 0.75, 1.35, 0.40, 0.50, 1.80
    };
    for (int i = 0; i < NUM_PRODUCTOS; i++) {
        p[i].codigo = i + 1;
        strcpy(p[i].nombre, nombres[i]);
        p[i].precio = precios[i];
        p[i].costo = costos[i];
        p[i].cantVendida = 0;
        p[i].subtotal = 0;
    }
}

void mostrarCatalogo(Producto p[]) {
    printf("\n%-8s %-20s %10s\n", "CODIGO", "PRODUCTO", "PRECIO");
    printf("----------------------------------------\n");
    for (int i = 0; i < NUM_PRODUCTOS; i++)
        printf("%-8d %-20s %10.2f\n", p[i].codigo, p[i].nombre, p[i].precio);
}

// Venta
void registrarVenta(Producto p[]) {
    int codigo, cantidad;

    mostrarCatalogo(p);
    do {
        codigo = leerEntero("\nCodigo del producto (1-14): ");
        if (codigo < 1 || codigo > NUM_PRODUCTOS)
            printf("  Error: codigo inexistente.\n");
    } while (codigo < 1 || codigo > NUM_PRODUCTOS);

    do {
        cantidad = leerEntero("Cantidad vendida: ");
        if (cantidad <= 0)
            printf("  Error: la cantidad debe ser mayor a cero.\n");
    } while (cantidad <= 0);

    Producto *prod = &p[codigo - 1];
    prod->cantVendida += cantidad;
    prod->subtotal = prod->cantVendida * prod->precio;

    printf("  Registrado: %d x %s = $%.2f\n",
           cantidad, prod->nombre, cantidad * prod->precio);
}

//Gastos
void registrarGasto(Gasto g[], int *numGastos) {
    if (*numGastos >= MAX_GASTOS) {
        printf("  Error: lista de gastos llena.\n");
        return;
    }
    float monto;
    leerCadena("Nombre del proveedor: ", g[*numGastos].proveedor, 30);
    do {
        monto = leerReal("Monto pagado: $");
        if (monto <= 0) printf("  Error: el monto debe ser mayor a cero.\n");
    } while (monto <= 0);
    g[*numGastos].monto = monto;
    (*numGastos)++;
    printf("  Gasto registrado.\n");
}

//Calculos
float calcularVentaTotal(Producto p[]) {
    float total = 0;
    for (int i = 0; i < NUM_PRODUCTOS; i++) total += p[i].subtotal;
    return total;
}

float calcularGastoTotal(Gasto g[], int n) {
    float total = 0;
    for (int i = 0; i < n; i++) total += g[i].monto;
    return total;
}

//Resumen del dia
void mostrarResumen(Producto p[], Gasto g[], int numGastos) {
    float ventaTotal = calcularVentaTotal(p);
    float gastoTotal = calcularGastoTotal(g, numGastos);
    float ganancia   = ventaTotal - gastoTotal;

    printf("\n================ RESUMEN DEL DIA ================\n");
    printf("%-4s %-18s %5s %10s %12s\n", "COD", "PRODUCTO", "CANT", "SUBTOTAL", "MARGEN");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < NUM_PRODUCTOS; i++) {
        if (p[i].cantVendida > 0) {
            float margen = p[i].subtotal - p[i].costo * p[i].cantVendida;
            printf("%-4d %-18s %5d %10.2f %12.2f\n",
                   p[i].codigo, p[i].nombre, p[i].cantVendida, p[i].subtotal, margen);
        }
    }

    printf("\nGastos a proveedores:\n");
    if (numGastos == 0) printf("  (ninguno)\n");
    for (int i = 0; i < numGastos; i++)
        printf("  - %-20s $%.2f\n", g[i].proveedor, g[i].monto);

    printf("\nVenta total del dia : $%.2f\n", ventaTotal);
    printf("Gastos proveedores  : $%.2f\n", gastoTotal);
    if (ganancia >= 0)
        printf("GANANCIA TOTAL      : $%.2f\n", ganancia);
    else
        printf("PERDIDA TOTAL       : -$%.2f\n", -ganancia);
    printf("=================================================\n");
}




int main(void) {
    Producto productos[NUM_PRODUCTOS];
    Gasto gastos[MAX_GASTOS];
    int numGastos = 0, opcion;

    cargarCatalogo(productos);

    do {
        printf("\n===== TIENDA MINORISTA =====\n");
        printf("1. Registrar venta\n");
        printf("2. Registrar gasto a proveedor\n");
        printf("3. Ver catalogo\n");
        printf("4. Resumen y ganancia del dia\n");
        printf("0. Salir\n");
        opcion = leerEntero("Opcion: ");

        switch (opcion) {
            case 1: registrarVenta(productos); break;
            case 2: registrarGasto(gastos, &numGastos); break;
            case 3: mostrarCatalogo(productos); break;
            case 4: mostrarResumen(productos, gastos, numGastos); break;
            case 0: mostrarResumen(productos, gastos, numGastos);
                    printf("Cierre de jornada. Hasta manana.\n"); break;
            default: printf("  Opcion invalida.\n");
        }
    } while (opcion != 0);

    return 0;
}
