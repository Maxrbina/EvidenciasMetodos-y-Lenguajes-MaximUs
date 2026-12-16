#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

/* Variables globales para controlar la pila y la expresion */
int k;
int tope = 0;
char pila[100];
char simbolo;

/* 
 * Funcion: obtener_prioridad
 * Entrada: un operador.
 * Hace: determina la prioridad del operador.
 * Retorna: 1 para + y -, 2 para * y /, 3 para ^ y 0 si no es operador.
 */
int obtener_prioridad(char operador) {
    if (operador == '+' || operador == '-') return 1;
    if (operador == '*' || operador == '/') return 2;
    if (operador == '^') return 3;
    return 0;
}

/* 
 * Funcion: es_operador
 * Entrada: un caracter.
 * Hace: comprueba si el caracter es un operador matematico.
 * Retorna: 1 si es operador, 0 si no lo es.
 */
int es_operador(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

/* 
 * Funcion: agregar_simbolo
 * Entrada: el arreglo de salida y un caracter.
 * Hace: agrega el operador a la expresion posfija seguido de un espacio.
 * Retorna: no retorna ningun valor (void).
 */
void agregar_simbolo(char *expPOST, char c) {
    expPOST[k++] = c;
    expPOST[k++] = ' ';
}

/* 
 * Funcion: conv_posfija
 * Entrada: expresion infija y arreglo donde se guardara el resultado.
 * Hace: convierte la expresion infija a posfija utilizando una pila.
 * Retorna: no retorna ningun valor (void).
 */
void conv_posfija(const char *expINF, char *expPOST) {
    int pos = 0;
    int fin, i;

    // Inicializa la pila y el indice de salida
    tope = 0;
    k = 0;

    // Recorre la expresion de izquierda a derecha
    while (expINF[pos] != '\0') {
        simbolo = expINF[pos];

        // Ignora los espacios en blanco
        if (isspace((unsigned char)simbolo)) {
            pos++;
        }

        // Si encuentra un parentesis de apertura, lo guarda en la pila
        else if (simbolo == '(') {
            tope++;
            pila[tope] = simbolo;
            pos++;
        }

        // Si encuentra un parentesis de cierre, extrae operadores hasta encontrar '('
        else if (simbolo == ')') {
            while (tope > 0 && pila[tope] != '(') {
                agregar_simbolo(expPOST, pila[tope]);
                tope--;
            }
            if (tope > 0) tope--;
            pos++;
        }

        // Si no es operador, identifica y copia el operando completo
        else if (!es_operador(simbolo)) {
            fin = pos;

            // Avanza hasta encontrar un espacio, operador o parentesis
            while (expINF[pos] != '\0' &&
                   !isspace((unsigned char)expINF[pos]) &&
                   !es_operador(expINF[pos]) &&
                   expINF[pos] != '(' &&
                   expINF[pos] != ')') {
                pos++;
            }

            // Agrega el operando a la expresion de salida
            for (i = fin; i < pos; i++)
                expPOST[k++] = expINF[i];

            expPOST[k++] = ' ';
        }

        // Si encuentra un operador, compara su prioridad con la pila
        else {
            // Extrae operadores de mayor o igual prioridad, excepto ^
            while (tope > 0 && pila[tope] != '(' &&
                   (obtener_prioridad(simbolo) < obtener_prioridad(pila[tope]) ||
                   (obtener_prioridad(simbolo) == obtener_prioridad(pila[tope]) && simbolo != '^'))) {
                agregar_simbolo(expPOST, pila[tope]);
                tope--;
            }

            // Guarda el operador actual en la pila
            tope++;
            pila[tope] = simbolo;
            pos++;
        }
    }

    // Agrega los operadores restantes de la pila a la salida
    while (tope > 0) {
        agregar_simbolo(expPOST, pila[tope]);
        tope--;
    }

    // Elimina el ultimo espacio de la expresion
    if (k > 0 && expPOST[k - 1] == ' ') k--;

    // Finaliza la cadena
    expPOST[k] = '\0';
}

/* 
 * Funcion: es_numero
 * Entrada: una cadena de caracteres.
 * Hace: comprueba si todos sus caracteres son digitos o signo negativo.
 * Retorna: 1 si es numero o 0 de otro modo.
 */
int es_numero(char *s) {
    if (s[0] == '\0') return 0;

    for (int i = 0; s[i]; i++)
        if (!isdigit((unsigned char)s[i]) && s[i] != '-') return 0;

    return 1;
}

// Funcion principal
int main(void) {

/* 
 * expINF: almacena la expresion infija.
 * expPOST: almacena la expresion posfija.
 * Si necesitas trabajar con expresiones mas largas,
 * puedes modificar el tamaño de los arreglos [100].
 */
    char expINF[100], expPOST[100];
    int opcion;
    FILE *f;

    // Muestra las opciones de entrada
    printf("1. Leer archivo\n");
    printf("2. Escribir manualmente\n");
    printf("Elige: ");
    scanf("%d", &opcion);
    getchar();

    // Opcion 1: lee una expresion desde un archivo
    if (opcion == 1) {
        // Obtiene el directorio home del usuario
        const char *home = getenv("HOME");

        if (home == NULL) {
            printf("No se pudo obtener el directorio HOME\n");
            return 1;
        }

        // Construye la ruta completa del archivo
        char ruta[256];
        snprintf(ruta, sizeof(ruta), "%s/posfija.txt", home);

        f = fopen(ruta, "r");

        // Comprueba si el archivo se pudo abrir
        if (f == NULL) {
            printf("No se encontro %s\n", ruta);
            return 1;
        }

        // Lee la expresion y elimina el salto de linea
        if (fgets(expINF, sizeof(expINF), f) == NULL) {
            printf("El archivo esta vacio\n");
            fclose(f);
            return 1;
        }
        expINF[strcspn(expINF, "\n")] = '\0';
        fclose(f);

        printf("Leido de archivo: %s\n", expINF);
    }

    // Opcion 2: captura manual de la expresion
    else {
        printf("Introduce la expresion infija: ");
        fgets(expINF, sizeof(expINF), stdin);
        expINF[strcspn(expINF, "\n")] = '\0';
    }

    // Convierte la expresion infija a posfija
    conv_posfija(expINF, expPOST);

    // Muestra la expresion posfija
    printf("Expresion posfija: %s\n", expPOST);

    return 0;
}
