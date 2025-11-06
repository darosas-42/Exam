#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

/*
 * REPRESENTACIÓN DEL TABLERO:
 * - Array board[n] donde board[i] = columna donde está la reina en la fila i
 * - Ejemplo: board[0]=1 significa "reina en fila 0, columna 1"
 * - Ventaja: Solo 1 reina por fila (garantizado por construcción)
 */

// Función para verificar si podemos colocar una reina en (row, col)
int is_safe(int *board, int row, int col)
{
    /*
     * VERIFICACIONES:
     * 1. Columna: ¿Hay otra reina en la misma columna?
     * 2. Diagonal \: ¿Hay otra reina en diagonal descendente?
     * 3. Diagonal /: ¿Hay otra reina en diagonal ascendente?
     * 
     * No verificamos fila porque solo ponemos 1 reina por fila
     */
    
    int i = 0;
    while (i < row)  // Revisar filas anteriores
    {
        // 1. Misma columna?
        if (board[i] == col)
            return 0;
        
        // 2. Diagonal \ (row-i == col-board[i])
        if (row - i == col - board[i])
            return 0;
        
        // 3. Diagonal / (row-i == board[i]-col)
        if (row - i == board[i] - col)
            return 0;
        
        i++;
    }
    
    return 1;  // Es seguro colocar la reina aquí
}

// Función para imprimir una solución
void print_solution(int *board, int n)
{
    /*
     * FORMATO DE SALIDA:
     * - '.' para casilla vacía
     * - 'Q' para reina
     * - Una línea por fila
     * - Línea vacía entre soluciones
     */
    
    int row = 0;
    while (row < n)
    {
        int col = 0;
        while (col < n)
        {
            if (board[row] == col)
                write(1, "Q", 1);
            else
                write(1, ".", 1);
            
            if (col < n - 1)
                write(1, " ", 1);
            
            col++;
        }
        write(1, "\n", 1);
        row++;
    }
    write(1, "\n", 1);
}

// Función recursiva de backtracking
void solve_n_queens(int *board, int row, int n)
{
    /*
     * ALGORITMO BACKTRACKING:
     * 
     * PARÁMETROS:
     * - board: Array con posiciones de reinas
     * - row: Fila actual donde intentamos colocar una reina
     * - n: Tamaño del tablero
     * 
     * CASO BASE:
     * - Si row == n, hemos colocado todas las reinas → SOLUCIÓN
     * 
     * CASO RECURSIVO:
     * - Para cada columna en la fila actual:
     *   1. Verificar si es seguro colocar la reina
     *   2. Colocar la reina (board[row] = col)
     *   3. Recursar para la siguiente fila
     *   4. Backtrack: probar otra columna
     */
    
    // ┌─────────────────────────────────────────────┐
    // │ CASO BASE: Todas las reinas colocadas      │
    // └─────────────────────────────────────────────┘
    if (row == n)
    {
        print_solution(board, n);
        return;
    }
    
    // ┌─────────────────────────────────────────────┐
    // │ CASO RECURSIVO: Probar cada columna        │
    // └─────────────────────────────────────────────┘
    int col = 0;
    while (col < n)
    {
        // ¿Es seguro colocar reina en (row, col)?
        if (is_safe(board, row, col))
        {
            // PASO 1: Colocar la reina
            board[row] = col;
            
            // PASO 2: Recursar para la siguiente fila
            solve_n_queens(board, row + 1, n);
            
            // PASO 3: Backtrack (implícito)
            // No necesitamos board[row] = -1 porque se sobreescribirá
        }
        
        col++;
    }
}

int main(int argc, char **argv)
{
    /*
     * VALIDACIÓN:
     * - Verificar que hay exactamente 1 argumento
     * - Verificar que es un número positivo
     * - N debe ser >= 4 para tener soluciones (aunque 1 también funciona)
     */
    
    if (argc != 2)
    {
        write(1, "Usage: ./n_queens N\n", 20);
        return 1;
    }
    
    int n = atoi(argv[1]);
    
    if (n <= 0)
    {
        write(1, "Error: N must be positive\n", 26);
        return 1;
    }
    
    // Casos especiales
    if (n == 2 || n == 3)
    {
        write(1, "No solution\n", 12);
        return 0;
    }
    
    // Alocar array para el tablero
    int *board = malloc(n * sizeof(int));
    if (!board)
        return 1;
    
    // Inicializar (opcional, no es necesario)
    int i = 0;
    while (i < n)
    {
        board[i] = -1;
        i++;
    }
    
    // Resolver el problema
    solve_n_queens(board, 0, n);
    
    free(board);
    return 0;
}
