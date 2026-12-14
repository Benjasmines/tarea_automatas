# Máquina de Turing - Descifrador

## Descripción General

Este programa implementa un simulador de **Máquina de Turing (MT)** precedido por una validación con **Autómata Finito Determinista (AFD)**. El sistema descifra cadenas que siguen un patrón específico: un número (1-2 dígitos) seguido de letras minúsculas.

## Autores
- Benjamín Uribe
- Alonso Duarte
- Samuel Delgado

## Flujo de Ejecución

### 1. Validación AFD (`validar_afd`)
Valida que la cadena de entrada pertenezca al lenguaje: **dígito(s) + letras minúsculas**
- Estados: q0 (inicio) → q0_cero/q1/q2/q3 → q4/q5 (final)
- Rechaza cadenas vacías o con caracteres inválidos
- Imprime traza de transiciones

### 2. Máquina de Turing (`ejecutar_mt`)
Si la cadena pasa el AFD, la MT procesa la cinta:

**Estados de la MT (q0-q8, donde q7 es FINAL):**
- **q0**: Lee primer dígito
- **q1**: Segundo dígito o detecta letra (caso 1 dígito)
- **q2**: Desplaza letras [a-z] una posición atrás (a→z, b→a, etc.)
- **q3**: Rebobina hasta '#' izquierdo
- **q4**: Maneja decena cuando unidad es 0
- **q5**: Convierte unidad 0 → 9
- **q6**: Borra segundo 0 → # y va a q7 (FINAL)
- **q8**: Decrementa o borra ('0' → '#') en números de 1 dígito

**Comportamiento:**
- Decrementa el número inicial
- Desplaza cada letra una posición atrás en el alfabeto (cifrado César -1)
- Registra todos los cambios en la cinta

### 3. Casos de Prueba (Opción 2)
```
"2jqnc"   → "1ipmb"
"13ubyn"  → "12taxm"
"0hola"   → (rechazado por AFD - no empieza con 1-9)
"26hola"  → "25gnkz"
```

## Compilación y Ejecución

```bash
gcc MT.c -o mt
./mt
```

## Estructura de Datos

- `Cambio`: Registro de cada modificación en la cinta (paso, estados, símbolo leído/escrito, movimiento, snapshot de cinta)
- `historial[]`: Array de hasta 5000 cambios
- Cinta de 500 celdas con centinelas '#'