//Integrantes: Benjamín Uribe, Alonso Duarte, Samuel Delgado

#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_STR 100
#define MAX_CINTA 500
#define MAX_CAMBIOS 5000

typedef struct {
    int paso;
    int origen, destino;
    char leido, escrito, mov;
    char cinta[MAX_STR + 6];
} Cambio;

const char *NOM_AFD[] = {"q0", "q0_cero", "q1", "q2", "q3", "q4 (FINAL)"};
const char *NOM_MT[]  = {"q0", "q1", "q2", "q3", "q4", "q5", "q6", "q7 (FINAL)", "q8"};

// Validación con Autómata Finito Determinístico (AFD)
bool validar_afd(const char *cad) {
    int est = 0; // 0:q0, 1:q0_cero, 2:q1, 3:q2, 4:q3, 5:q4(FINAL), -1:error
    int len = (int)strlen(cad);
    if (len == 0) return false;

    printf("\n--- Validación AFD ---\n");
    for (int i = 0; i < len; i++) {
        char c = cad[i];
        int sig = -1;

        if (est == 0) {
            if (c == '0') sig = 1;
            else if (c == '1') sig = 2;
            else if (c == '2') sig = 3;
            else if (c >= '3' && c <= '9') sig = 4;
        } else if (est == 1 || est == 2) {
            if (c >= '0' && c <= '9') sig = 4;
            else if (c >= 'a' && c <= 'z') sig = 5;
        } else if (est == 3) {
            if (c >= '0' && c <= '5') sig = 4;
            else if (c >= 'a' && c <= 'z') sig = 5;
        } else if (est == 4 || est == 5) {
            if (c >= 'a' && c <= 'z') sig = 5;
        }

        printf("  delta(%s, '%c') -> %s\n", NOM_AFD[est], c, (sig == -1) ? "ERROR" : NOM_AFD[sig]);
        est = sig;
        if (est == -1) return false;
    }
    return (est == 5);
}

//Máquina de Turing y Registro de Cambios
void ejecutar_mt(const char *entrada) {
    char cinta[MAX_CINTA];
    memset(cinta, '#', sizeof(cinta));

    int len = (int)strlen(entrada);
    int ini = 100; // Posición inicial del cabezal
    memcpy(&cinta[ini], entrada, len);

    Cambio historial[MAX_CAMBIOS];
    int n_cambios = 0, pasos = 0;
    int est = 0, pos = ini; // q7 (est == 7) es el único estado final

    while (est != 7 && est != -1) {
        char leido = cinta[pos];
        char esc = leido, mov = 'D';
        int sig = -1;

        switch (est) {
            case 0: // q0: primer dígito
                if (leido >= '0' && leido <= '9') { sig = 1; }
                break;
            case 1: // q1: segundo dígito o detección de letra (caso 1 dígito)
                if (leido >= '1' && leido <= '9')      { esc = leido - 1; sig = 2; }
                else if (leido == '0')                 { mov = 'I'; sig = 4; }
                else if (leido >= 'a' && leido <= 'z') { mov = 'I'; sig = 8; }
                break;
            case 2: // q2: desplaza letras [a-z] una posición atrás
                if (leido >= 'a' && leido <= 'z') { esc = (leido == 'a') ? 'z' : leido - 1; sig = 2; }
                else if (leido == '#')            { mov = 'I'; sig = 3; }
                break;
            case 3: // q3: rebobina hasta '#' izquierdo
                if ((leido >= 'a' && leido <= 'z') || (leido >= '0' && leido <= '9')) { mov = 'I'; sig = 3; }
                else if (leido == '#') { sig = 0; }
                break;
            case 4: // q4: manejo de decena cuando unidad es 0
                if (leido == '1' || leido == '2') { esc = leido - 1; sig = 5; }
                else if (leido == '0')            { esc = '#'; sig = 6; }
                break;
            case 5: // q5: convierte unidad 0 -> 9
                if (leido == '0') { esc = '9'; sig = 2; }
                break;
            case 6: // q6: borra segundo 0 -> # y va al estado final q7
                if (leido == '0') { esc = '#'; sig = 7; }
                break;
            case 8: // q8: decrementa o borra ('0' -> '#') en números de 1 dígito
                if (leido >= '1' && leido <= '9') { esc = leido - 1; sig = 2; }
                else if (leido == '0')            { esc = '#'; sig = 7; }
                break;
        }

        if (sig == -1) { est = -1; break; }

        pasos++;
        cinta[pos] = esc;

        // Guardar solo los pasos donde se modificó la cinta
        if (leido != esc && n_cambios < MAX_CAMBIOS) {
            Cambio *c = &historial[n_cambios++];
            c->paso = pasos;
            c->origen = est;
            c->destino = sig;
            c->leido = leido;
            c->escrito = esc;
            c->mov = mov;
            strncpy(c->cinta, &cinta[ini - 1], len + 2);
            c->cinta[len + 2] = '\0';
        }

        pos += (mov == 'D') ? 1 : -1;
        est = sig;
    }

    printf("\n--- Registro de Cambios en la Cinta (%d cambios) ---\n", n_cambios);
    for (int i = 0; i < n_cambios; i++) {
        printf("Paso %-3d | %s -> %-10s | '%c'->'%c' (%c) | Cinta: %s\n",
               historial[i].paso, NOM_MT[historial[i].origen], NOM_MT[historial[i].destino],
               historial[i].leido, historial[i].escrito, historial[i].mov, historial[i].cinta);
    }

    char salida[MAX_STR] = {0};
    int k = 0;
    for (int i = ini; i < ini + len; i++) {
        if (cinta[i] != '#') salida[k++] = cinta[i];
    }

    printf("\n--- Resultado Final ---\n");
    printf("Estado alcanzado : %s\n", NOM_MT[est]);
    printf("Pasos totales    : %d\n", pasos);
    printf("Cadena descifrada: \"%s\"\n", salida);
}

void procesar(const char *cad) {
    printf("\n==================================================\n");
    printf("ENTRADA: \"%s\"\n", cad);
    if (validar_afd(cad)) {
        printf("[AFD] Cadena VÁLIDA. Iniciando Máquina de Turing...\n");
        ejecutar_mt(cad);
    } else {
        printf("[AFD] Cadena RECHAZADA. No pertenece al lenguaje de entrada.\n");
    }
    printf("==================================================\n");
}

int main(void) {
    int op;
    char cadena[MAX_STR];

    do {
        printf("\n1. Ingresar cadena\n2. Probar casos del enunciado\n3. Salir\nOpción: ");
        if (scanf("%d", &op) != 1) {
            while (getchar() != '\n');
            continue;
        }

        if (op == 1) {
            printf("Cadena cifrada: ");
            scanf(" %99[^\n]", cadena);
            procesar(cadena);
        } else if (op == 2) {
            procesar("2jqnc");
            procesar("13ubyn");
            procesar("0hola");
            procesar("26hola");
        }
    } while (op != 3);

    return 0;
}