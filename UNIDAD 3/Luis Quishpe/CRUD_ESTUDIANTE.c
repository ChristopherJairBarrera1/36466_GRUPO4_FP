#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <direct.h>

#define CARPETA "Estudiante"
#define ARCHIVO "Estudiante/Estudiante.txt"
#define TEMPORAL "Estudiante/temporal.txt"
#define DOMINIO_CORREO "@espe.edu.ec"
#define NOTA_APROBACION 14.0f
#define LONG_ID 9
#define TAM_BUFFER 100
#define TAM_LINEA 300

// RF01: Estructura que agrupa los datos del estudiante
typedef struct {
    char id[LONG_ID + 1];
    char apellidos[50];
    char nombres[50];
    char correo[80];
    float notaP1;
    float notaP2;
    float notaP3;
    float promedio;
    char estado[15];
} Estudiante;

// FUNCIONES
void crearCarpeta(void);
void limpiarBuffer(void);
void leerLinea(char destino[], int tam);
int validarID(char id[]);
int validarCorreo(const char correo[]);
float ingresarNota(char mensaje[]);
void calcularPromedio(Estudiante *e);
void pedirID(char id[]);
void capturarDatos(Estudiante *e);
int leerRegistro(const char linea[], Estudiante *e);
void escribirRegistro(FILE *archivo, const Estudiante *e);
int existeID(const char id[]);
int guardarEstudiante(const Estudiante *e);
void mostrarMenu(void);
int leerOpcion(void);
void registrarEstudiante(void);
void listarEstudiantes(void);
void modificarEstudiante(void);
void eliminarEstudiante(void);

int main(void)
{
    int opcion;

    // RF07: Crear carpeta de trabajo
    crearCarpeta();

    // Menu principal: se repite hasta que el usuario elija salir
    do
    {
        mostrarMenu();
        opcion = leerOpcion();

        switch (opcion)
        {
            case 1:
                registrarEstudiante();
                break;
            case 2:
                listarEstudiantes();
                break;
            case 3:
                modificarEstudiante();
                break;
            case 4:
                eliminarEstudiante();
                break;
            case 5:
                printf("\nFin del programa.\n");
                break;
            default:
                printf("\nERROR: Opcion invalida. Elija del 1 al 5.\n");
        }
    } while (opcion != 5);

    return 0;
}

// Muestra las opciones del menu
void mostrarMenu(void)
{
    printf("--------------------------------------------\n");
    printf("      SISTEMA DE ESTUDIANTES ESPE\n");
    printf("--------------------------------------------\n");
    printf("1. Ingresar estudiante\n");
    printf("2. Enlistar estudiantes\n");
    printf("3. Modificar estudiante\n");
    printf("4. Eliminar estudiante\n");
    printf("5. Salir\n");
    printf("Seleccione una opcion: ");
}

// Lee la opcion del menu; devuelve -1 si no se ingreso un numero
int leerOpcion(void)
{
    char buffer[TAM_BUFFER];
    int opcion;

    leerLinea(buffer, sizeof(buffer));
    if (sscanf(buffer, "%d", &opcion) != 1)
        return -1;
    return opcion;
}

// RF07: Crea la carpeta Estudiante (si ya existe, no pasa nada)
void crearCarpeta(void)
{
    _mkdir(CARPETA);
}

// Limpia los caracteres sobrantes del buffer de entrada
void limpiarBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
        // descarta caracteres
    }
}

// Lee una linea de forma segura y le quita el salto de linea
void leerLinea(char destino[], int tam)
{
    if (fgets(destino, tam, stdin) == NULL)
    {
        destino[0] = '\0';
        return;
    }
    if (strchr(destino, '\n') == NULL)
    {
        limpiarBuffer(); // la linea era mas larga que el buffer
    }
    destino[strcspn(destino, "\n")] = '\0';
}

// RF02: Valida formato L + 8 digitos (longitud total 9)
int validarID(char id[])
{
    int i;
    if (strlen(id) != 9)
        return 0;
    if (id[0] != 'L' && id[0] != 'l')
        return 0;
    for (i = 1; i < 9; i++)
    {
        if (!isdigit((unsigned char)id[i]))
            return 0;
    }
    id[0] = 'L';
    return 1;
}

// RF04: Valida que el correo termine en @espe.edu.ec
int validarCorreo(const char correo[])
{
    size_t lc = strlen(correo);
    size_t ld = strlen(DOMINIO_CORREO);
    if (lc <= ld)
        return 0;
    return strcmp(correo + lc - ld, DOMINIO_CORREO) == 0;
}

// RF05: Pide una nota y valida que este entre 0 y 20
float ingresarNota(char mensaje[])
{
    float nota;
    do
    {
        printf("%s", mensaje);
        scanf("%f", &nota);
        limpiarBuffer();
        if (nota < 0 || nota > 20)
            printf("ERROR: La nota debe estar entre 0 y 20.\n");
    } while (nota < 0 || nota > 20);
    return nota;
}

// RF06: Calcula el promedio y define el estado (>= 14 APROBADO)
void calcularPromedio(Estudiante *e)
{
    e->promedio = (e->notaP1 + e->notaP2 + e->notaP3) / 3.0f;
    if (e->promedio >= NOTA_APROBACION)
        strcpy(e->estado, "APROBADO");
    else
        strcpy(e->estado, "NO APROBADO");
}

// RF02: Pide un ID hasta que tenga el formato correcto
void pedirID(char id[])
{
    char buffer[TAM_BUFFER];
    do
    {
        printf("Ingrese ID (Ej. L00007077): ");
        leerLinea(buffer, sizeof(buffer));
        if (!validarID(buffer))
            printf("ERROR: Formato de ID incorrecto.\n");
    } while (!validarID(buffer));
    strcpy(id, buffer);
}

// RF03 a RF06: Pide apellidos, nombres, correo y notas (el ID no se toca)
void capturarDatos(Estudiante *e)
{
    // RF03: Apellidos y nombres
    printf("Ingrese apellidos: ");
    leerLinea(e->apellidos, sizeof(e->apellidos));
    printf("Ingrese nombres: ");
    leerLinea(e->nombres, sizeof(e->nombres));

    // RF04: Correo ingresado y validado
    do
    {
        printf("Ingrese correo institucional: ");
        leerLinea(e->correo, sizeof(e->correo));
        if (!validarCorreo(e->correo))
            printf("ERROR: El correo debe terminar en %s\n", DOMINIO_CORREO);
    } while (!validarCorreo(e->correo));

    // RF05: Notas P1, P2 y P3
    e->notaP1 = ingresarNota("Ingrese Nota P1: ");
    e->notaP2 = ingresarNota("Ingrese Nota P2: ");
    e->notaP3 = ingresarNota("Ingrese Nota P3: ");

    // RF06: Promedio y estado
    calcularPromedio(e);
}

// Convierte una linea del archivo en un Estudiante; devuelve 1 si fue valida
int leerRegistro(const char linea[], Estudiante *e)
{
    int campos = sscanf(linea, "%9[^|]|%49[^|]|%49[^|]|%79[^|]|%f|%f|%f|%f|%14[^\n]",
                        e->id, e->apellidos, e->nombres, e->correo,
                        &e->notaP1, &e->notaP2, &e->notaP3,
                        &e->promedio, e->estado);
    return campos == 9;
}

// Escribe un Estudiante en el archivo con el formato del taller
void escribirRegistro(FILE *archivo, const Estudiante *e)
{
    fprintf(archivo, "%s|%s|%s|%s|%.2f|%.2f|%.2f|%.2f|%s\n",
            e->id, e->apellidos, e->nombres, e->correo,
            e->notaP1, e->notaP2, e->notaP3,
            e->promedio, e->estado);
}

// Revisa si un ID ya esta registrado en el archivo
int existeID(const char id[])
{
    FILE *archivo = fopen(ARCHIVO, "r");
    char linea[TAM_LINEA];
    Estudiante e;

    if (archivo == NULL)
        return 0;

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        if (leerRegistro(linea, &e) && strcmp(e.id, id) == 0)
        {
            fclose(archivo);
            return 1;
        }
    }
    fclose(archivo);
    return 0;
}

// RF07 y RF08: Guarda en modo append para no borrar registros previos
// Devuelve 1 si guardo bien, 0 si hubo error
int guardarEstudiante(const Estudiante *e)
{
    FILE *archivo = fopen(ARCHIVO, "a");
    if (archivo == NULL)
    {
        printf("\nPROBLEMAS EN LA APERTURA DEL ARCHIVO\n");
        return 0;
    }
    escribirRegistro(archivo, e);
    fclose(archivo);
    return 1;
}

// OPCION 1: Ingresar un estudiante nuevo
void registrarEstudiante(void)
{
    Estudiante e;

    printf("\n******************************************\n");
    printf("         REGISTRO DE ESTUDIANTE ESPE\n");

    pedirID(e.id);
    if (existeID(e.id))
    {
        printf("ERROR: Ya existe un estudiante con ese ID.\n");
        return;
    }

    capturarDatos(&e);

    printf("\nPromedio: %.2f\n", e.promedio);
    printf("Estado  : %s\n", e.estado);

    if (guardarEstudiante(&e))
        printf("Registro guardado correctamente.\n");
    else
        exit(1); // termina si no se pudo abrir el archivo
}

// OPCION 2: Enlistar todos los estudiantes registrados
void listarEstudiantes(void)
{
    FILE *archivo = fopen(ARCHIVO, "r");
    char linea[TAM_LINEA];
    Estudiante e;
    int total = 0;

    if (archivo == NULL)
    {
        printf("\nNo hay estudiantes registrados.\n");
        return;
    }

    printf("\n%-10s %-20s %-20s %-28s %5s %5s %5s %6s %-12s\n",
           "ID", "APELLIDOS", "NOMBRES", "CORREO",
           "P1", "P2", "P3", "PROM", "ESTADO");

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        if (leerRegistro(linea, &e))
        {
            printf("%-10s %-20s %-20s %-28s %5.2f %5.2f %5.2f %6.2f %-12s\n",
                   e.id, e.apellidos, e.nombres, e.correo,
                   e.notaP1, e.notaP2, e.notaP3, e.promedio, e.estado);
            total++;
        }
    }
    fclose(archivo);

    if (total == 0)
        printf("No hay estudiantes registrados.\n");
    else
        printf("\nTotal de estudiantes: %d\n", total);
}

// OPCION 3: Modificar los datos de un estudiante (se busca por ID)
void modificarEstudiante(void)
{
    char idBuscar[LONG_ID + 1];
    char linea[TAM_LINEA];
    Estudiante e;
    int encontrado = 0;
    FILE *original;
    FILE *temporal;

    printf("\n--- MODIFICAR ESTUDIANTE ---\n");
    pedirID(idBuscar);

    original = fopen(ARCHIVO, "r");
    if (original == NULL)
    {
        printf("\nNo hay estudiantes registrados.\n");
        return;
    }
    temporal = fopen(TEMPORAL, "w");
    if (temporal == NULL)
    {
        printf("\nPROBLEMAS EN LA APERTURA DEL ARCHIVO\n");
        fclose(original);
        return;
    }

    // Se copia cada registro al temporal; el buscado se reemplaza por el nuevo
    while (fgets(linea, sizeof(linea), original) != NULL)
    {
        if (leerRegistro(linea, &e))
        {
            if (strcmp(e.id, idBuscar) == 0)
            {
                encontrado = 1;
                printf("\nIngrese los nuevos datos de %s:\n", e.id);
                capturarDatos(&e);
            }
            escribirRegistro(temporal, &e);
        }
    }
    fclose(original);
    fclose(temporal);

    if (encontrado)
    {
        remove(ARCHIVO);
        rename(TEMPORAL, ARCHIVO);
        printf("\nRegistro modificado correctamente.\n");
    }
    else
    {
        remove(TEMPORAL);
        printf("\nNo se encontro un estudiante con ese ID.\n");
    }
}

// OPCION 4: Eliminar un estudiante (se busca por ID)
void eliminarEstudiante(void)
{
    char idBuscar[LONG_ID + 1];
    char linea[TAM_LINEA];
    Estudiante e;
    int encontrado = 0;
    FILE *original;
    FILE *temporal;

    printf("\n--- ELIMINAR ESTUDIANTE ---\n");
    pedirID(idBuscar);

    original = fopen(ARCHIVO, "r");
    if (original == NULL)
    {
        printf("\nNo hay estudiantes registrados.\n");
        return;
    }
    temporal = fopen(TEMPORAL, "w");
    if (temporal == NULL)
    {
        printf("\nPROBLEMAS EN LA APERTURA DEL ARCHIVO\n");
        fclose(original);
        return;
    }

    // Se copian todos los registros al temporal, menos el que se elimina
    while (fgets(linea, sizeof(linea), original) != NULL)
    {
        if (leerRegistro(linea, &e))
        {
            if (strcmp(e.id, idBuscar) == 0)
                encontrado = 1;
            else
                escribirRegistro(temporal, &e);
        }
    }
    fclose(original);
    fclose(temporal);

    if (encontrado)
    {
        remove(ARCHIVO);
        rename(TEMPORAL, ARCHIVO);
        printf("\nRegistro eliminado correctamente.\n");
    }
    else
    {
        remove(TEMPORAL);
        printf("\nNo se encontro un estudiante con ese ID.\n");
    }
}
