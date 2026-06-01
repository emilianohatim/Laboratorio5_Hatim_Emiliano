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

/** @file main.c
 ** @brief 
 **/

/* === Headers files inclusions ================================================================ */

#include "calculadora.h"
#include <stdio.h>

/* === Macros definitions ====================================================================== */

/* === Private data type declarations ========================================================== */

/* === Private function declarations =========================================================== */

/* === Private variable definitions ============================================================ */

/* === Public variable definition  ============================================================= */

/* === Private function definitions ============================================================ */

/* === Public function implementation ========================================================== */

/**
 * @brief Función principal
 * 
 * Modificar las cadenas de carácteres constantes para obtener los resultados de 
 * las operaciones matemáticas (suma, resta, multiplicación y división)
 * 
 * @return int Resultado de las operaciones matemáticas
 */
int main(void){
    static const char suma[] = "4+5";
    static const char producto[] = "4*5";
    static const char resta[] = "5-4";
    static const char division[] = "5/4";

    calculator_t calculator = Calculator_Create();
    Calculator_ADD_operation(calculator, '+', operation_add);
    Calculator_ADD_operation(calculator, '-', operation_substract);
    Calculator_ADD_operation(calculator, '*', operation_multiply);
    Calculator_ADD_operation(calculator, '/', operation_divide);

    printf("%s= %d\n", suma, Calculator_Calculate(calculator, suma));
    printf("%s= %d\n", resta, Calculator_Calculate(calculator, resta));
    printf("%s= %d\n", producto, Calculator_Calculate(calculator, producto));
    printf("%s= %d\n", division, Calculator_Calculate(calculator, division));

    return 0;
}

/* === End of documentation ==================================================================== */