/**
 * Implementación en C de la práctica, para que tengáis una
 * versión funcional en alto nivel de todas las funciones que debéis 
 * implementar en ensamblador.
 * Desde este código se realizan las llamadas a las subrutinas de ensamblador. 
 * ESTE CÓDIGO NO SE PUEDE MODIFICAR Y NO SE DEBE ENTREGAR.
 **/

#include <stdio.h>
#include <termios.h>    //termios, TCSANOW, ECHO, ICANON
#include <unistd.h>     //STDIN_FILENO

/**
 * Constantes.
 **/
#define DimMatrix 5      //dimensión de la matriz 5x5
#define SizeMatrix  DimMatrix*DimMatrix //=9

/**
 * Definición de variables globales.
 **/
extern int developer;	 //Variable declarada en ensamblador que indica el nombre del programador


/**
 * Definición de las funciones en C.
 **/
void  clearscreen_C();
void  gotoxyP2_C(int, int);
void  printchP2_C(char);
char  getchP2_C();

char  printMenuP2_C();
void  printBoardP2_C();

void  updateBoardP2_C(char[DimMatrix][DimMatrix], short);
void  posCurScreenP2_C(long);
long  moveCursorP2_C(char, long);
long  searchSpaceNextToP2_C(long, char[DimMatrix][DimMatrix]);
char  moveTileP2_C(long, char[DimMatrix][DimMatrix],char);
char  checkEndP2_C(char[DimMatrix][DimMatrix],short, char);
void  printMessageP2_C(char);
void  playP2_C();


/**
 * Definición de las subrutinas en ensamblador que se llaman desde C.
 **/
void  updateBoardP2(char[DimMatrix][DimMatrix], long);
void  posCurScreenP2(long);
long  moveCursorP2(char, long);
long  searchSpaceNextToP2(long, char[DimMatrix][DimMatrix]);
char  moveTileP2(long, char[DimMatrix][DimMatrix],char);
char  checkEndP2(char[DimMatrix][DimMatrix],long, char);
void  playP2();


/**
 * Borrar la pantalla
 * 
 * Variables globales utilizadas:   
 * Ninguna
 * 
 * Parámetros de entrada: 
 * Ninguno
 *   
 * Parámetros de salida: 
 * Ninguno
 * 
 * Esta función no se llama desde ensamblador
 * y no hay definida una subrutina de ensamblador equivalente.
 **/
void clearScreen_C(){
   
    printf("\x1B[2J");
    
}


/**
 * Situar el cursor en una fila y una columna de la pantalla
 * en función de la fila (rowScreen) y de la columna (colScreen)
 * recibidos como parámetro.
 * 
 * Variables globales utilizadas:   
 * Ninguna
 * 
 * Parámetros de entrada: 
 * rdi(edi): (rowScreen): Fila.
 * rsi(esi): (colScreen): Columna.
 * 
 * Parámetros de salida: 
 * Ninguno
 * 
 * Se ha definido una subrutina en ensamblador equivalente 'gotoxyP2' 
 * para poder llamar a esta función guardando el estado de los registros 
 * del procesador. Esto se hace porque las funciones de C no mantienen 
 * el estado de los registros.
 * El paso de parámetros es equivalente.
 **/
void gotoxyP2_C(int rowScreen, int colScreen){
   
   printf("\x1B[%d;%dH",rowScreen,colScreen);
   
}


/**
 * Mostrar un carácter (c) en pantalla, recibido como parámetro,
 * en la posición donde está el cursor.
 * 
 * Variables globales utilizadas:   
 * Ninguna
 * 
 * Parámetros de entrada: 
 * rdi(dil): (c): Carácter que queremos mostrar.
 * 
 * Parámetros de salida: 
 * Ninguno
 * 
 * Se ha definido una subrutina en ensamblador equivalente 'printchP2' 
 * para llamar a esta función guardando el estado de los registros del 
 * procesador. Esto se hace porque las funciones de C no mantienen 
 * el estado de los registros.
 * El paso de parámetros es equivalente.
 **/
void printchP2_C(char c){
   
   printf("%c",c);
   
}


/**
 * Leer una tecla y devolver el carácter asociado 
 * sin mostrarlo en pantalla. 
 * 
 * Variables globales utilizadas:   
 * Ninguna
 * 
 * Parámetros de entrada: 
 * Ninguno
 * 
 * Parámetros de salida: 
 * rax(al): (c): Carácter leído de teclado.
 * 
 * Se ha definido una subrutina en ensamblador equivalente 'getchP2' 
 * para llamar a esta función guardando el estado de los registros del 
 * procesador. Esto se hace porque las funciones de C no mantienen 
 * el estado de los registros.
 * El paso de parámetros es equivalente.
 **/
char getchP2_C(){

   int c;   

   static struct termios oldt, newt;

   /*tcgetattr obtener los parámetros del terminal
   STDIN_FILENO indica que se escriban los parámetros de la entrada estándar (STDIN) sobre oldt*/
   tcgetattr( STDIN_FILENO, &oldt);
   /*se copian los parámetros*/
   newt = oldt;

   /* ~ICANON para tratar la entrada de teclado carácter a carácter no como línea completa acabada con /n
      ~ECHO para que no muestre el carácter leído*/
   newt.c_lflag &= ~(ICANON | ECHO);          

   /*Fijar los nuevos parámetros del terminal para la entrada estándar (STDIN)
   TCSANOW indica a tcsetattr que cambie los parámetros inmediatamente.*/
   tcsetattr( STDIN_FILENO, TCSANOW, &newt);

   /*Leer un carácter*/
   c=getchar();                 
    
   /*restaurar los parámetros originales*/
   tcsetattr( STDIN_FILENO, TCSANOW, &oldt);

   /*Devolver el carácter leído*/
   return (char)c;
   
}

/**
 * Mostrar en pantalla el menú del juego y pedir una opción.
 * Solo acepta una de las opciones correctas del menú ('0'-'8') o ESC.
 * 
 * Variables globales utilizadas:   
 * (developer):((char;)&developer): variable definida en el código ensamblador.
 * 
 * Parámetros de entrada: 
 * Ninguno
 * 
 * Parámetros de salida: 
 * rax(al): (charac): Opción elegida del menú, leída del teclado.
 * 
 * Esta función no se llama desde ensamblador
 * y no hay definida una subrutina de ensamblador equivalente.
 */
char printMenuP2_C(){
	
   clearScreen_C();
   gotoxyP2_C(1,1);
   printf("                           \n");
   printf("        Developed by:      \n");
   printf("     ( %s )    \n",(char *)&developer);
   printf(" _________________________ \n");
   printf("|                         |\n");
   printf("|         MAIN MENU       |\n");
   printf("|_________________________|\n");
   printf("|                         |\n");
   printf("|   1. updateBoard        |\n");
   printf("|   2. posCurScreen       |\n");
   printf("|   3. moveCursor         |\n");
   printf("|   4. searchSpaceNextTo  |\n");
   printf("|   5. moveTile           |\n");
   printf("|   6. checkEnd           |\n");
   printf("|   7. Play Game          |\n");
   printf("|   8. Play Game C        |\n");
   printf("|   0. Exit               |\n");
   printf("|_________________________|\n");
   printf("|                         |\n");
   printf("|        OPTION:          |\n");
   printf("|_________________________|\n");  

   char charac =' ';
    while (charac < '0' || charac > '8') {
      gotoxyP2_C(20,18);      
      charac = getchP2_C();   
   }
   return charac;
   
}


/**
 * Mostrar el tablero de juego en la pantalla. Las líneas del tablero.
 * 
 * Variables globales utilizadas:	
 * Ninguna
 * 
 * Parámetros de entrada: 
 * Ninguno
 * 
 * Parámetros de salida: 
 * Ninguno
 * 
 * Esta función no se llama desde ensamblador
 * y no hay definida una subrutina de ensamblador equivalente.
 */
void printBoardP2_C(){

   gotoxyP2_C(1,1);                                  //Filas
                                                     //Tablero
   printf(" ___________________________________\n"); //01
   printf("|                                   |\n"); //02
   printf("|          24-PUZZLE  v1.0          |\n"); //03
   printf("|                                   |\n"); //04
   printf("|  Order the tiles alphabetically!  |\n"); //05
   printf("|___________________________________|\n"); //06
   printf("|                                   |\n"); //07
   //                 12  16  20  24  28              <- Columnas Tablero               
   printf("|          0   1   2   3   4        |\n"); //08
   printf("|        +---+---+---+---+---+      |\n"); //09
   printf("|      0 |   |   |   |   |   |      |\n"); //10
   printf("|        +---+---+---+---+---+      |\n"); //11
   printf("|      1 |   |   |   |   |   |      |\n"); //12
   printf("|        +---+---+---+---+---+      |\n"); //13
   printf("|      2 |   |   |   |   |   |      |\n"); //14
   printf("|        +---+---+---+---+---+      |\n"); //15
   printf("|      3 |   |   |   |   |   |      |\n"); //16
   printf("|        +---+---+---+---+---+      |\n"); //17
   printf("|      4 |   |   |   |   |   |      |\n"); //18
   printf("|        +---+---+---+---+---+      |\n"); //19
   printf("|                                   |\n"); //20
   printf("|         Remaining Moves [_]       |\n"); //21
   printf("|___________________________________|\n"); //22
   printf("|                                   |\n"); //23
   printf("|   (i)Up (j)Left (k)Down (l)Right  |\n"); //24
   printf("|   (Space) move tile  (ESC)  Exit  |\n"); //25
   printf("|___________________________________|\n"); //26
            
}


/**
 * Mostrar los valores de la matriz (t), recibida como parámetro, en la
 * pantalla, dentro del tablero, en las posiciones correspondientes.
 * Recorrer toda la matriz por filas, de izquierda a derecha y de arriba abajo.
 * Para recorrer la matriz en ensamblador, el índice va de 0 (posición [0][0])
 * hasta 24 (posición [4][4]) en incrementos de 1, ya que los datos son 
 * de tipo char (BYTE) de 1 byte, y para cada elemento de la matriz:
 * Coloca el cursor en la pantalla llamando a la función gotoxyP2_C.
 * La posición inicial del cursor es la fila 10 de la pantalla (fila 0 
 * de la matriz), columna 12 de la pantalla (columna 0 de la matriz).
 * Mostrar los caracteres en cada posición de la matriz (t) 
 * llamando a la función printchP2_C.
 * Actualiza la columna (colScreen) de 4 en 4 y al cambiar de fila
 * (rowScreen) en 2.
 * Mostrar los movimientos que quedan por realizar (m), recibidos como parámetro,
 * dentro del tablero en la fila 21 y la columna 28 de la pantalla.
 *
 * Variables globales utilizadas:
 * Ninguna
 *
 * Parámetros de entrada:
 * rdi(rdi): (t): Dirección de la matriz donde se almacenan las fichas del juego.
 * rsi(rsi): (m): Movimientos restantes para colocar las fichas.
 *
 * Parámetros de salida:
 * Ninguno
 *
 * Esta función no se invoca desde el ensamblador.
 * Existe una subrutina equivalente en ensamblador 'updateBoardP2',
 * cuyo paso de parámetros es equivalente.
 */
void updateBoardP2_C(char t[DimMatrix][DimMatrix], short m){

   int i, j;
   int rowScreen, colScreen;
   rowScreen = 10;
   for (i=0;i<DimMatrix;i++){
	  colScreen = 12;
      for (j=0;j<DimMatrix;j++){
         gotoxyP2_C(rowScreen, colScreen);
         printchP2_C(t[i][j]);
         colScreen = colScreen + 4;
      }
      rowScreen = rowScreen + 2;
   }
   
   gotoxyP2_C(21,28);
   m = m + '0';
   printchP2_C((char)m);
   
}

/**
 * Posicionar el cursor en la pantalla, dentro del panel, en función de 
 * la variable (p), recibida como parámetro. 
 * Para calcular la posición del cursor en pantalla (rowScreen) y 
 * (colScreen) utilizar estas fórmulas:
 * rowScreen=10+(p/DimMatrix)*2 
 * colScreen=12+(p%DimMatrix)*4 
 * Para posicionar el cursor llamar a la función gotoxyP2_C. 
 * 
 * Variables globales utilizadas: 
 * Ninguna 
 * 
 * Parámetros de entrada: 
 * rdi(rdi): (p): Posición del cursor en la matriz (tiles). 
 * 
 * Parámetros de salida: 
 * Ninguna 
 * 
 * Esta función no se llama desde ensamblador. 
 * En la subrutina de ensamblador equivalente 'posCurScreenP2', 
 * el paso de parámetros es equivalente.
 */
void posCurScreenP2_C(long p) {

   int rowScreen= 10+((int)p/DimMatrix)*2;
   int colScreen= 12+((int)p%DimMatrix)*4;
   gotoxyP2_C(rowScreen, colScreen);
   
}


/**
 * Mover el cursor en la dirección indicada por la variable (c), recibida 
 * como parámetro ('i':arriba, 'k':bajo, 'j':izquierda o 'l':derecha). 
 * Actualizar la posición (p), recibida como parámetro, controlando que 
 * no salga del tablero y devolver el valor actualizado. 
 * 
 * No se debe posicionar el cursor en la pantalla. 
 * 
 * Variables globales utilizadas: 
 * Ninguna 
 * 
 * Parámetros de entrada: 
 * rdi(dil): (c): Carácter leído de teclado. 
 * rsi(rsi): (p): Posición del cursor en la matriz tiles. 
 * 
 * Parámetros de salida: 
 * rax(rax): (p): Posición del cursor en la matriz tiles. 
 * 
 * Esta función no se llama desde ensamblador. 
 * Hay una subrutina en ensamblador equivalente 'moveCursorP2', 
 * el paso de parámetros es equivalente.
 */
long moveCursorP2_C(char c, long p){

   int i = (int)p/DimMatrix;
   int j = (int)p%DimMatrix;
   switch(c){
      case 'i':
         if (i > 0) {
			p = p - DimMatrix;
         }
      break;
      case 'k':
         if (i < (DimMatrix-1)) {
			p = p + DimMatrix;
         }
      break;
      case 'j':
         if (j > 0) {
			p = p - 1;
         }
      break;
      case 'l':
         if (j < (DimMatrix-1)) {
			p = p + 1;
         }
      break;
   }
   
   return p;

}


/**
 * Buscar si el espacio en blanco está a la izquierda, a la derecha, arriba o abajo 
 * de la posición del cursor (p) dentro de la matriz (t), recibidos como parámetro. 
 * No mirar si hay espacio, si la posición está fuera del tablero. 
 * Si la posición del espacio está al lado de la posición del cursor 
 * actualizar la variable (spacePos) con la posición del espacio. 
 * Si no está junto a la posición del cursor (spacePos=SizeMatrix). 
 * Devolver (spacePos). 
 * 
 * Variables globales utilizadas: 
 * Ninguna 
 * 
 * Parámetros de entrada: 
 * rdi(rdi): (t): Dirección de la matriz donde guardamos las fichas del juego. 
 * rsi(rsi): (p): Posición del cursor en la matriz (tiles). 
 * 
 * Parámetros de salida: 
 * rax(rax): (spacePos): Posición del espacio dentro de la matriz. 
 * 
 * Esta función no se llama desde ensamblador. 
 * Hay una subrutina en ensamblador equivalente 'searchSpaceNextToP2', 
 * el paso de parámetros es equivalente.
 */
long searchSpaceNextToP2_C(long p, char t[DimMatrix][DimMatrix]){

   long spacePos = SizeMatrix;
   int  row = (int)p/DimMatrix;
   int  col = (int)p%DimMatrix;
   
   if(col>0           && t[row][col-1]==' ') spacePos = p-1;//left
   if(col<DimMatrix-1 && t[row][col+1]==' ') spacePos = p+1;//right
   if(row>0           && t[row-1][col]==' ') spacePos = p-DimMatrix;//up
   if(row<DimMatrix-1 && t[row+1][col]==' ') spacePos = p+DimMatrix;//down
   
   return spacePos;
}


/**
 * Mover la ficha de la casilla donde está el cursor (p), 
 * recibida como parámetro, en la casilla donde se encuentra el espacio (spacePos), 
 * obtenida llamando la función searchSpaceNextToP2_C. 
 * 
 * Si la casilla donde está el espacio (spacePos), está al lado 
 * (arriba, abajo, izquierda o derecha) de la casilla donde 
 * está el cursor (p) en la matriz (t) (spacePos!=SizeMatrix): 
 * - Mover la ficha donde está el cursor a la casilla donde está el espacio y 
 * poner el espacio en la casilla donde está el cursor, en la matriz (tiles). 
 * Si no, no hacer el movimiento y poner (status=2), recibida como parámetro. 
 * 
 * Devolver la variable (status). 
 * 
 * No se debe mostrar la matriz con los cambios, se hace en updateBoardP2_C(). 
 * 
 * Variables globales utilizadas: 
 * Ninguna 
 * 
 * Parámetros de entrada: 
 * rdi (rdi): (p)     : Posición del cursor en la matriz (tiles). 
 * rsi (rsi): (t)     : Dirección de la matriz donde guardamos las fichas del juego. 
 * rdx (dl) : (status): Estado del juego. 
 * 
 * Parámetros de salida: 
 * rax (al) : (status): Estado del juego. 
 * 
 * Esta función no se llama desde ensamblador. 
 * Hay una subrutina en ensamblador equivalente 'moveTileP2', 
 * el paso de parámetros es equivalente.
 */
char moveTileP2_C(long p, char t[DimMatrix][DimMatrix], char status){

   int   rowCur  =((int)p/DimMatrix);// En ensamblador no es necesario hacer este cálculo.
   int   colCur  =((int)p%DimMatrix);// Para acceder a la matriz tiles se utiliza p.
   
   long  spacePos = searchSpaceNextToP2_C(p,t);
   
   int   rowSpace=((int)spacePos/DimMatrix);// En ensamblador no es necesario hacer este cálculo.
   int   colSpace=((int)spacePos%DimMatrix);// Para acceder a la matriz tiles se utiliza spacePos.
   
   if ( spacePos != SizeMatrix ){	 

      t[rowSpace][colSpace]	= t[rowCur][colCur];
      t[rowCur][colCur]		= ' ';
      
   } else {
      status = 2;
   }

   return status;
  
}


/**
 * Verificar si hemos terminado el juego. 
 * Comprobar si quedan movimientos (m>0), si quedan movimientos, comprobar 
 * si la matriz (t) está ordenada (t[pos]<t[pos+1]). 
 * Para comprobar si la matriz está ordenada, recorrer toda la matriz (t) 
 * por filas de izquierda a derecha y de arriba abajo comparando cada posición 
 * (p) con la siguiente matriz (p+1). 
 * Si la posición (p) es mayor o igual que la posición (p+1) la matriz 
 * no está ordenada, indicarlo poniendo (sorted=0) y detener la búsqueda. 
 * Si la matriz está ordenada (sorted==1) poner (status=4) para indicar 
 * que se ha ganado, sino, 
 * Si se han agotado los movimientos (m == 0), poner (status=3) por 
 * indicar que se ha perdido.
 * Devolver (status). 
 * 
 * Variables globales utilizadas: 
 * Ninguna 
 * 
 * Parámetros de entrada: 
 * rdi (rdi): (tiles) : Dirección de la matriz donde guardamos las fichas del juego. 
 * rsi (rsi): (m)     : Movimientos que quedan para ordenar las fichas. 
 * rdx (dl) : (status): Estado del juego. 
 * 
 * Parámetros de salida: 
 * rax (al): (status): Estado del juego. 
 *                     1: Continuamos jugando. 
 *                     2: No se ha podido hacer el movimiento. 
 *                     3: Pierdes, No quedan movimientos. 
 *                     4: Ganas, todas las fichas están ordenadas. 
 * 
 * Esta función no se llama desde ensamblador. 
 * Hay una subrutina en ensamblador equivalente 'checkEndP2', 
 * el paso de parámetros es equivalente.
 */
char checkEndP2_C(char t[DimMatrix][DimMatrix], short m, char status) {
   
   int  sorted = 1;
   long p=0;
   int  i=0, j=0;
   int  inext=0, jnext=0;
   while ((p<SizeMatrix-2) && (sorted==1)){
     i = (int)p / DimMatrix;      // En ensamblador no es necesario
     j = (int)p % DimMatrix;      // calcular la 'i' y la 'j'. Utilizamos 'p'.
     p++;
     inext = ((int)p) / DimMatrix;// En ensamblador no es necesario
     jnext = ((int)p) % DimMatrix;// calcular la 'inext' y la 'jnext'. Utilizamos 'p+1'.
     if (t[i][j]>=t[inext][jnext]) {
       sorted = 0;
       p = SizeMatrix;
     }
   }
   if (sorted == 1) status = 4; 
   else if (m == 0) status = 3;

   return status;
   
}


/**
 * Mostrar un mensaje debajo del tablero según el valor de la variable 
 * (status), recibida como parámetro. 
 * (status): 0: Salir, hemos pulsado la tecla 'ESC' para salir. 
 *           1: Continuamos jugando. 
 *           2: No se ha podido hacer el movimiento. 
 *           3: Pierdas, No quedan movimientos. 
 *           4: Gana, todas las fichas están ordenadas. 
 * 
 * Variables globales utilizadas: 
 * Ninguna
 * 
 * Parámetros de entrada: 
 * rdi (dil): (status): Estado del juego. 
 * 
 * Parámetros de salida: 
 * Ninguna 
 * 
 * Se ha definido un subrutina en ensamblador equivalente 'printMessageP2' para 
 * llamar a esta función guardando el estado de los registros del procesador. 
 * Esto se hace porque las funciones de C no mantienen el estado de los 
 * registros, el paso de parámetros es equivalente.
 */
void printMessageP2_C(char status) {

   gotoxyP2_C(27, 2);
   
   switch(status){
      case 0:
         printf("<<<<<<< EXIT: (ESC) Pressed >>>>>>>");
      break;
      case 1:
         printf("===========  NEXT MOVE  ===========");
      break;
      case 2:
         printf("**********  CAN'T  MOVE  **********");
      break;
      case 3:
         printf("------ SORRY, NO MORE MOVES! ------");
      break;
      case 4:
         printf("++++++++ SORTED!!! YOU WIN ++++++++");
      break;
   }
   
}


/**
* Juego del 24-PUZZLE. 
 * Función principal del juego. 
 * Permite jugar al juego del 24-PUZZLE gritando todas las funcionalidades. 
 * 
 * Pseudo-código: 
 * Mostrar el tablero de juego llamando a la función printBoardP2_C. 
 * Inicializar el estado del juego, (state=1). 
 * Inicializar los movimientos que se pueden realizar (moves = 9). 
 * Actualizar el tablero de juego llamando a la función updateBoardP2_C. 
 * 
 * Mientras (state==1) hacer: 
 *   Posicionar el cursor dentro del panel llamando a la función posCurScreenP2_C. 
 *   Leer una tecla (charac) llamando la función getchP2_C. 
 *   Según la tecla leída haremos lo siguiente: 
 *    - ['i','j','k' o 'l'] desplazar el cursor según la dirección 
 *      elegida llamando la función moveCursorP2_C. 
 *    - [' '] Mover la ficha de la casilla donde está el cursor, a la 
 *      casilla donde está el espacio llamando a la función moveTileP2_C. 
 *      Si se puede hacer el movimiento (state!=2) decrementar 
 *      los movimientos que quedan (muevas). 
 *    - '<ESC>' (código ASCII 27) poner (state = 0) para salir. 
 *   Actualizar el tablero de juego llamando a la función updateBoardP2_C. 
 *   Verificar si se han agotado los movimientos o el tablero está ordenado 
 *   llamando la función checkEndP2_C. 
 *   Mostrar un mensaje debajo del tablero según el valor de la 
 *   variable (state) llamando a la función printMessageP2_C. 
 *   Si no se ha podido hacer movimiento (state == 2) poner 
 *   (state = 1) para continuar jugando. 
 * Fin mientras. 
 * 
 * Antes de salir, esperar a que se pulse una tecla llamando la función 
 * getchP2_C para terminar. 
 * 
 * Variables globales utilizadas: 
 * Ninguna 
 * 
 * Parámetros de entrada: 
 * rdi (rdi): (tiles): Dirección de la matriz donde guardamos las fichas del juego. 
 * 
 * Parámetros de salida: 
 * Ninguna 
 * 
 * Esta función no se llama desde ensamblador. 
 * Se ha definido una subrutina de ensamblador equivalente 'playP2' para 
 * llamar a las subrutinas del juego definidas en ensamblador.
 */
void playP2_C(char tiles[DimMatrix][DimMatrix]){
	
   long pos = 24;      //Posición del cursor dentro de la matriz tiles (5x5),
                       //spacePos [0 : (SizeMatrix-1)].
	                   //Fila = pos / DimMatrix  [0 : (DimMatrix-1)]
                       //Columna = pos % DimMatrix [0 : (DimMatrix-1)]

   long spacePos = 0;  //Posición del espacio dentro de la matriu tiles (5x5),
                       //spacePos [0 : (SizeMatrix-1)].
	                   //Fila = pos / DimMatrix  [0 : (DimMatrix-1)]
                       //Columna = pos % DimMatrix [0 : (DimMatrix-1)]
                    
   char state = 1;     //0: Salir, hemos pulsado la tecla 'ESC' para salir. 
                       //1: Continuamos jugando. 
                       //2: No se ha podido realizar el movimiento. 
                       //3: Pierdes, No quedan movimientos. 
                       //4: Ganas, todas las fichas están ordenadas. 

   short moves = 9;    //Movimientos que quedan para ordenar las fichas. 

   char charac;        //Carácter leído de teclado y para escribir a pantalla.
   
   printBoardP2_C();
   state = 1;
   moves = 9;
  
   updateBoardP2_C(tiles, moves);
   
   while (state == 1) {     //Bucle principal.

	  posCurScreenP2_C(pos);
      charac = getchP2_C();                   
      if (charac >= 'i' && charac <= 'l') {
		 pos = moveCursorP2_C(charac, pos);
      } else if (charac == ' ') {
		  state = moveTileP2_C(pos, tiles, state);
   	      if (state != 2) {
              moves--;
          }
      } else if (charac == 27) {
            state = 0;
      }
      
      updateBoardP2_C(tiles, moves);
      state = checkEndP2_C(tiles,moves,state);
      printMessageP2_C(state);
      if (state == 2) state = 1; 
      
   }
   getchP2_C(); 
   
}


/** 
* Programa Principal 
* 
* ATENCIÓN: Puede probar la funcionalidad de las subrutinas que se deben 
* desarrollar sacando los comentarios de la llamada a la función 
* equivalente implementada en C que hay debajo en cada opción. 
* Para el juego completo hay una opción para la versión en ensamblador y 
* una opción por el juego en C.
*/
int main(){   

   // Matriz 5x5 donde guardamos las fichas del juego.
   char tiles[DimMatrix][DimMatrix]    = { {'A','B','C','D','E'},
                                           {'F','G','H','I','J'},
                                           {'K','L','M','N','O'},
                                           {'P','Q','R','T','X'},
                                           {'U','V','W','S',' '}, };
                                        
   long pos;        //Posición del cursor en la matriz tiles (5x5), 
                    //spacePos [0 : (SizeMatrix-1)]. 
                    //Fila = pos / DimMatrix [0 : (DimMatrix-1)] 
                    //Columna = pos % DimMatrix [0 : (DimMatrix-1)] 

   long spacePos;   //Posición del espacio dentro de la matriz tiles (5x5), 
                    //spacePos [0 : (SizeMatrix-1)]. 
                    //Fila = pos / DimMatrix [0 : (DimMatrix-1)] 
                    //Columna = pos % DimMatrix [0 : (DimMatrix-1)] 

   char state = 1;  //0: Salir, hemos pulsado la tecla 'ESC' para salir. 
                    //1: Continuamos jugando. 
                    //2: No se ha podido realizar el movimiento. 
                    //3: Pierdes, No quedan movimientos. 
                    //5: Error, no se ha encontrado el espacio. 

   short moves = 9; //Movimientos que quedan para ordenar las fichas. 


   char charac;     //Carácter leído de teclado y para escribir a pantalla. 
   int rowScreen;   //Fila para posicionar el cursor en la pantalla. 
   int colScreen;   //Columna para posicionar el cursor en la pantalla.   

   char op = '9';
   long cursorPos;
   
   while (op != '0') {
     op = printMenuP2_C();   
     switch(op){
        case '1'://Actualizar el contenido del tablero.
          printBoardP2_C(); 
          //=======================================================
          updateBoardP2(tiles, moves);
          ///updateBoardP2_C(tiles, moves); 
          //=======================================================
          gotoxyP2_C(27, 12);
          printf("Press any key ");
          getchP2_C();
        break;
        case '2'://Posicionar el cursor dentro del tablero.  
          printBoardP2_C();
          updateBoardP2_C(tiles, moves);
          pos = 24; 
          gotoxyP2_C(27,12);
          printf("Press any key ..."); 
          //=======================================================
             posCurScreenP2(pos);
             ///posCurScreenP2_C(pos);
          //=======================================================
          getchP2_C();
        break;
        case '3': //Mover el cursor en la dirección indicada.  
          printBoardP2_C();
          gotoxyP2_C(27, 12);
          printf("Press i,j,k,l: ");
          updateBoardP2_C(tiles, moves);
          cursorPos = 24;
          posCurScreenP2_C(cursorPos);
          charac = getchP2_C();   
          if (charac>='i' && charac<='l') {
          //=======================================================
             cursorPos = moveCursorP2(charac, cursorPos);
             ///cursorPos = moveCursorP2_C(charac, cursorPos);
          //=======================================================
          }
          gotoxyP2_C(27,12);
          if(cursorPos!=24){
             printf(" Press any key ...");
             posCurScreenP2_C(cursorPos);
          } else { 
			 printf("  Can't move!!!   ");
		  }
          getchP2_C();
        break;
        case '4'://Busca donde está el espacio en blanco dentro de la matriz (tiles).
          printBoardP2_C();
          gotoxyP2_C(27, 12);
          printf("  Press <Space>    ");
          updateBoardP2_C(tiles, moves);
          cursorPos = 19; ///cursorPos=20; no pot fer moviment
          posCurScreenP2_C(cursorPos);
           charac = getchP2_C();   
          if (charac!=' ') {
			 gotoxyP2_C(27, 12);
			 printf("Incorrect key ...");
		  } else {
          //=======================================================        
            spacePos = searchSpaceNextToP2(cursorPos,tiles);
            ///spacePos = searchSpaceNextToP2_C(cursorPos,tiles);
          //=======================================================
             if (spacePos < SizeMatrix) {
				gotoxyP2_C(27, 12);
				printf(" Press any key ...");
				cursorPos = spacePos; 
				posCurScreenP2_C(cursorPos);
			 } else {
				gotoxyP2_C(27, 1);
				printf("ERROR->No SPACE next to this position");
			 }
	      } 
          getchP2_C();
        break;
        case '5'://Mover la ficha donde hay el espacio.  
          printBoardP2_C();
          gotoxyP2_C(27, 12);
          printf("Press <SPACE>: ");
          updateBoardP2_C(tiles, moves);
          cursorPos = 19; ///cursorPos=20; no pot fer moviment
          posCurScreenP2_C(cursorPos);
          charac = getchP2_C();   
          if (charac>=' ') {
          //=======================================================
             state = moveTileP2(cursorPos, tiles, state);
             ///state = moveTileP2_C(cursorPos, tiles, state);
          //=======================================================
	      }
          updateBoardP2_C(tiles, moves);
          if (state != 2) {
             gotoxyP2_C(27,12);
             printf(" Press any key ...");
             spacePos = cursorPos;
             posCurScreenP2_C(cursorPos);
          } else {			 
             printMessageP2_C(state);
          }
          getchP2_C();
        break;
        case '6': // Verificar el estado del juego.
          printBoardP2_C();    
          moves = 0;
          updateBoardP2_C(tiles, moves);
          posCurScreenP2_C(cursorPos);
          //=======================================================
            ///state = checkEndP2(tiles, moves, state);
            state = checkEndP2_C(tiles, moves, state);
          //=======================================================
          printMessageP2_C(state);
          getchP2_C();  
        break;
        case '7': //Juego completo en Ensamblador. 
          //=======================================================
          playP2(tiles);
          //=======================================================
        break;
        case '8': //Juego completo en C.    
          //=======================================================
          playP2_C(tiles);
          //=======================================================
        break;
      }
   }
   printf("\n\n");
   
   return 0;
   
}
