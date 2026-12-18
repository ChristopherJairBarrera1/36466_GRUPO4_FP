/*
 * UNIVERSIDAD DE LAS FUERZAS ARMADAS ESPE
 * Fundamentos de Programación - NRC 36466
 * Actividad Unidad 3 - Grupo 3
 * Fecha: 16/12/2026
 *
 * Programa: muestra el mensaje "GAME OVER" carácter por carácter
 * y al final "INSERT COIN".
 */

#include <stdio.h>
#include <string.h>

#define N 10
#define M 12

struct mensaje
{
    char game_over[N];
    char se_acabo[M];
};

typedef struct mensaje men;

void prn_cad(men *, int);

int main()
{
    men mensaje;
    int i;

    /* Inicializar game_over con la cadena "GAME OVER" */
    strcpy(mensaje.game_over, "GAME OVER");

    /* Bucle que aumenta progresivamente los caracteres impresos */
    for (i = 1; i <= 9; i++)
    {
        prn_cad(&mensaje, i);
        printf("\n");
    }

    /* Al terminar, imprimir el contenido de se_acabo */
    printf("%s\n", mensaje.se_acabo);

    return 0;
}

void prn_cad(men *p, int n)
{
    int i;

    /* Copiar "INSERT COIN" en se_acabo (strcpy añade '\0' automáticamente) */
    strcpy(p->se_acabo, "INSERT COIN");

    /* Imprimir los primeros n caracteres de game_over, uno por uno */
    for (i = 0; i < n; i++)
    {
        printf("%c", p->game_over[i]);
    }
}
