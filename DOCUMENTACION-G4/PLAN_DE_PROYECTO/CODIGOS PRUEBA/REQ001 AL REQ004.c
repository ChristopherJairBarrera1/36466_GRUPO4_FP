#include <stdio.h>

//   REQ001: Registrar producto y cantidad vendida
//   REQ002: Manejar el precio individual fijo de cada producto
//   REQ003: Calcular de forma automatica el subtotal de cada producto
//   REQ004: Calcular y mostrar la venta total del dia
int main()
{
    int codigo, cantidad, i;
    float subtotal;
    float ventaTotal = 0;                 // REQ004

    // REQ001: nombres de los productos (codigos 1 a 14)
    char *productos[14] = {
        "Papas", "Galletas", "Gomitas", "Chicles",
        "Chupetes", "Chifles", "Doritos", "Cheetos",
        "Agua", "Refrescos", "Arroz", "Azucar",
        "Leche", "Aceite"
    };

    // REQ002: precio fijo de cada producto (mismo orden que los codigos)
    float precios[14] = {
        0.50, 0.35, 0.25, 0.10,
        0.15, 0.60, 0.75, 0.75,
        0.60, 1.00, 1.20, 1.10,
        1.00, 2.50
    };

    // REQ001: cantidades vendidas por producto
    int vendidos[14] = {0};

    printf("REGISTRO DE VENTAS DEL DIA\n");

    while (1)
    {
        printf("\nCODIGOS DE PRODUCTOS\n");

        for (i = 0; i < 14; i++)
        {
            printf("%d. %s - $%.2f\n", i + 1, productos[i], precios[i]);
        }

        printf("0. Terminar\n");
        printf("\nIngrese el codigo del producto: ");

        if (scanf("%d", &codigo) != 1)
        {
            printf("Error: debe ingresar un numero.\n");
            break;
        }

        if (codigo == 0)
        {
            break;
        }

        if (codigo < 1 || codigo > 14)
        {
            printf("Error: el producto no existe.\n");
            continue;
        }

        printf("Producto seleccionado: %s\n", productos[codigo - 1]);
        printf("Ingrese la cantidad vendida: ");

        if (scanf("%d", &cantidad) != 1)
        {
            printf("Error: debe ingresar un numero.\n");
            break;
        }

        while (cantidad <= 0)
        {
            printf("Error: la cantidad debe ser mayor a cero.\n");
            printf("Ingrese nuevamente la cantidad: ");

            if (scanf("%d", &cantidad) != 1)
            {
                printf("Error: debe ingresar un numero.\n");
                return 0;
            }
        }

        // REQ003: subtotal = cantidad * precio individual
        subtotal = cantidad * precios[codigo - 1];

        // REQ004: se suma el subtotal a la venta total
        ventaTotal += subtotal;

        // REQ001: se acumula la cantidad vendida del producto
        vendidos[codigo - 1] += cantidad;

        printf("Precio individual: $%.2f\n", precios[codigo - 1]);
        printf("Subtotal: $%.2f\n", subtotal);
        printf("Producto registrado correctamente.\n");
    }

    // Resumen de ventas
    printf("\nRESUMEN DEL DIA\n");

    for (i = 0; i < 14; i++)
    {
        if (vendidos[i] > 0)
        {
            printf("%s: %d unidades\n", productos[i], vendidos[i]);
        }
    }

    printf("\nVENTA TOTAL DEL DIA: $%.2f\n", ventaTotal);
    printf("Registro finalizado.\n");

    return 0;
}
