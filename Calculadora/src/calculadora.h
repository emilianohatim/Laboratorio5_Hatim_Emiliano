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

#ifndef CALCULADORA_H_
#define CALCULADORA_H_

/** @file calculadora.h
 ** @author Emiliano Hatim (emilianohatim01@gmail.com)
 ** @brief Declaraciones públicas de la clabe para el manejo de calculadoras
 ** @version 1.0
 * @date 2026-05
 * @copyright Copyright (c) 2026
 **/

/* === Headers files inclusions ==================================================================================== */

#include <stdbool.h>

/* === Header for C++ compatibility ================================================================================ */

#ifdef __cplusplus
extern "C" {
#endif

/* === Public macros definitions =================================================================================== */

/* === Public data type declarations =============================================================================== */

/**
 * @brief Estructura para representar las calculadoras
 * 
 */
typedef struct calculator_s * calculator_t;

/**
 * @brief Tipo de datos para las funciones de operación
 * 
 */
typedef int (*operation_func_t)(int, int);

/* === Public variable declarations ================================================================================ */

/* === Public function declarations ================================================================================ */

/**
 * @brief Función para crear el objeto calculadora
 * 
 * @return calculator_t Puntero al nuevo objeto calculadora creado
 */
calculator_t Calculator_Create(void);

/**
 * @brief Función para añadir una operación a la calculadora
 * 
 * @param calculator Carácter que representa el simbolo de la operación
 * @param func Puntero a la función 
 * @return true Operación registrada 
 * @return false Error en la operación
 */
bool Calculator_ADD_operation(calculator_t calculator, char operator, operation_func_t func);

/**
 * @brief Evalúa una expresión matemática simple en formato de texto
 * 
 * @param calculator Puntero al objeto calculadora
 * @param expression Cadena de texto constante con la operación a calcular
 * @return int resultado numérico de la operación
 */
int Calculator_Calculate(calculator_t calculator, const char * expression);

/**
 * @brief Operación de suma entre dos numeros enteros
 * 
 * @param a Primer operando
 * @param b Segundo operando
 * @return int resultado de la suma
 */
int operation_add(int a, int b);

/**
 * @brief Operación de resta entre dos numeros enteros
 * 
 * @param a Primer operando
 * @param b Segundo operando
 * @return int resultado de la resta
 */
int operation_substract(int a, int b);

/**
 * @brief Operación de multiplicación entre dos numeros enteros
 * 
 * @param a Primer operando
 * @param b Segundo operando
 * @return int resultado de la multiplicación
 */
int operation_multiply(int a, int b);

/**
 * @brief Operación de división entre dos numeros enteros
 * 
 * @param a Primer operando
 * @param b Segundo operando
 * @return int resultado de la división
 */
int operation_divide(int a, int b);

/* === End of conditional blocks =================================================================================== */

#ifdef __cplusplus
}
#endif

#endif /* CALCULADORA_H_ */