/*********************************************************************************************************************
Copyright 2016-2026, Laboratorio de Microprocesadores
Facultad de Ciencias Exactas y Tecnologia
Universidad Nacional de Tucuman
http://www.microprocesadores.unt.edu.ar/

Copyright 2016-2026, Emiliano Hatim <emilianohatim01@gmail.com>

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal in
the Software without restriction, including without limitation the rights to
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
the Software, and to permit persons to whom the Software is furnished to do so,
subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

SPDX-License-Identifier: MIT
*************************************************************************************************/

/** @file calculadora.c
 ** @brief implementacion de la clase para el manejo de las calculadoras
 **/

/* === Headers files inclusions ================================================================ */

#include "calculadora.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/* === Macros definitions ====================================================================== */

#ifndef MAX_OPERACIONES
#define MAX_OPERACIONES 16
#endif

/* === Private data type declarations ========================================================== */

/**
 * @brief Puntero a nodo de operación
 * 
 */
typedef struct operation_s * operation_t;

/**
 * @brief Estructura de un nodo para la lista enlazada de operaciones
 * guarda un símbolo matemático y la funcion asociada a él
 */
struct operation_s{
    char operator;
    operation_func_t func;
    operation_t next;
};

/**
 * @brief Estructura principal privada del objeto calculadora
 * 
 */
struct calculator_s{
    operation_t operations;
};

/* === Private function declarations =========================================================== */

/**
 * @brief Busca secuencialmente un operador matemático en la lista enlazada
 * 
 * @param calculator Puntero al objeto calculadora 
 * @param operator Carácter del operador que se desea encontrar 
 * @return operation_t Puntero al nodo que contiene la operación
 */
static operation_t FindOperation(calculator_t calculator, char operator);

/* === Private variable definitions ============================================================ */

/* === Public variable definition  ============================================================= */

/* === Private function definitions ============================================================ */

/**
 * @brief Busca secuencialmente un operador matemático en la lista enlazada
 * 
 * @param calculator Puntero al objeto calculadora 
 * @param operator Carácter del operador que se desea encontrar 
 * @return operation_t Puntero al nodo que contiene la operación
 */
static operation_t FindOperation(calculator_t calculator, char operator){
    operation_t current = calculator->operations;
    while (current != NULL){
        if(current->operator == operator){
            return current;
        }
        current = current->next;
    }
    return NULL;
}

/* === Public function implementation ========================================================== */

/**
 * @brief Función para crear el objeto calculadora
 * 
 * @return calculator_t Puntero al nuevo objeto calculadora creado
 */
calculator_t Calculator_Create(void){
    calculator_t self = malloc(sizeof(struct calculator_s));
    if (self){
        self->operations = NULL;
    }
    return self;
}

/**
 * @brief Función para añadir una operación a la calculadora
 * 
 * @param calculator Carácter que representa el simbolo de la operación
 * @param func Puntero a la función 
 * @return true Operación registrada 
 * @return false Error en la operación
 */
bool Calculator_ADD_operation(calculator_t calculator, char operator, operation_func_t func){
    if (!calculator || !func || FindOperation(calculator, operator)){
        return false;
    }
    operation_t operation = malloc(sizeof(struct operation_s));
    if (operation){
        operation->operator = operator;
        operation->func = func;
        operation->next = calculator->operations;
        calculator->operations = operation;
        return true;
    }
    return false;
}

/**
 * @brief Evalúa una expresión matemática simple en formato de texto
 * 
 * @param calculator Puntero al objeto calculadora
 * @param expression Cadena de texto constante con la operación a calcular
 * @return int resultado numérico de la operación
 */
int Calculator_Calculate(calculator_t calculator, const char * expression){
    int a = 0, b = 0;
    char operator = 0;
    int result = 0;
    char * endptr = NULL;

    if (!calculator || !expression){
        return 0;
    }

    a = (int) strtol(expression, &endptr, 10);
    operator = *endptr;
    if (operator == 0) {
        return 0;
    }
    b = (int) strtol(endptr + 1, NULL, 10);

    operation_t operation = FindOperation(calculator, operator);
    if (operation){
        result = operation->func(a, b);
    }
    return result;
}

/**
 * @brief Operación de suma entre dos numeros enteros
 * 
 * @param a Primer operando
 * @param b Segundo operando
 * @return int resultado de la suma
 */
int operation_add(int a, int b){
    return a + b; 
}

/**
 * @brief Operación de resta entre dos numeros enteros
 * 
 * @param a Primer operando
 * @param b Segundo operando
 * @return int resultado de la resta
 */
int operation_substract(int a, int b){
    return a - b;
}

/**
 * @brief Operación de multiplicación entre dos numeros enteros
 * 
 * @param a Primer operando
 * @param b Segundo operando
 * @return int resultado de la multiplicación
 */
int operation_multiply(int a, int b){
    return a * b;
}

/**
 * @brief Operación de división entre dos numeros enteros
 * 
 * @param a Primer operando
 * @param b Segundo operando
 * @return int resultado de la división
 */
int operation_divide(int a, int b){
    if (b == 0){
        printf("Error: División por cero\n");
    }
    return a / b;
}

/* === End of documentation ==================================================================== */