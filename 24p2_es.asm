section .note.GNU-stack noalloc noexec nowrite progbits
section .data               
;Cambiar Nombre y Apellido por vuestros datos.
developer db "Jesus_Iglesias_Bosch",0

;Constante que también está definida en C.
DimMatrix    equ 5 
SizeMatrix   equ (DimMatrix*DimMatrix) ;=25

section .text            

;Variables definidas en ensamblador.
global developer                        

;Subrutinas de ensamblador que se llaman desde C.
global updateBoardP2, posCurScreenP2, moveCursorP2
global searchSpaceNextToP2, moveTileP2, checkEndP2, playP2

;Funciones de C que se llaman desde ensamblador.
extern clearScreen_C,  gotoxyP2_C, getchP2_C, printchP2_C
extern printBoardP2_C, printMessageP2_C   


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;; ATENCIÓN: Recordad que en ensamblador las variables y los parámetros 
;;   de tipo 'char' se deben asignar a registros de tipo  
;;   BYTE (1 byte): al, ah, bl, bh, cl, ch, dl, dh, sil, dil, ..., r15b
;;   los de tipo 'short' se deben asignar a registros de tipo 
;;   WORD (2 bytes): ax, bx, cx, dx, si, di, ...., r15w
;;   los de tipo 'int' se deben asignar a registros de tipo 
;;   DWORD (4 bytes): eax, ebx, ecx, edx, esi, edi, ...., r15d
;;   los de tipo 'long' se deben asignar a registros de tipo 
;;   QWORD (8 bytes): rax, rbx, rcx, rdx, rsi, rdi, ...., r15
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; Las subrutinas en ensamblador que se debe modificar para
;; adaptar su funcionalidad e implementar el paso de parámetros son:
;;   updateBoardP2, posCurScreenP2, moveCursorP2
;;   searchSpaceNextToP2, moveTileP2, checkEndP2
;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Esta subrutina se da hecha. NO LA PODEIS MODIFICAR.
; Situar el cursor en una fila y una columna de la pantalla
; en función de la fila (edi) y de la columna (esi) recibidos como 
; parámetro llamando a la función gotoxyP2_C.
; 
; Variables globales utilizadas:	
; Ninguna
; 
; Parámetros de entrada: 
; (rowScreen): rdi(edi) : Fila de la pantalla donde se sitúa el cursor.
; (colScreen): rsi(esi) : Columna de la pantalla donde se sitúa el cursor.
;
; Parámetros de salida: 
; Ninguno
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
gotoxyP2:
   push rbp
   mov  rbp, rsp
   ;guardamos el estado de los registros del procesador porque
   ;las funciones de C no mantienen el estado de los registros.
   push rax
   push rbx
   push rcx
   push rdx
   push rsi
   push rdi
   push r8
   push r9
   push r10
   push r11
   push r12
   push r13
   push r14
   push r15

   ; Cuando llamamos a la función gotoxyP2_C(int row_num, int col_num) desde ensamblador 
   ; el primer parámetro (row_num) debe pasarse por el registro rdi(edi), y
   ; el segundo  parámetro (col_num) debe pasarse por el registro rsi(esi).	
   call gotoxyP2_C
 
   ;restaurar el estado de los registros que se han guardado en la pila.
   pop r15
   pop r14
   pop r13
   pop r12
   pop r11
   pop r10
   pop r9
   pop r8
   pop rdi
   pop rsi
   pop rdx
   pop rcx
   pop rbx
   pop rax

   mov rsp, rbp
   pop rbp
   ret


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Esta subrutina se da hecha. NO LA PODEIS MODIFICAR.
; Mostrar un carácter (dil) en la pantalla, recibido como parámetro, 
; en la posición donde está el cursor llamando a la función printchP2_C.
; 
; Variables globales utilizadas:	
; Ninguna
; 
; Parámetros de entrada: 
; (c) : rdi(dil) : Carácter a mostrar.
; 
; Parámetros de salida: 
; Ninguno
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
printchP2:
   push rbp
   mov  rbp, rsp
   ;guardamos el estado de los registros del procesador porque
   ;las funciones de C no mantienen el estado de los registros.
   push rax
   push rbx
   push rcx
   push rdx
   push rsi
   push rdi
   push r8
   push r9
   push r10
   push r11
   push r12
   push r13
   push r14
   push r15

   ; Cuando llamamos a la función printchP2_C(char c) desde ensamblador, 
   ; el parámetro (c) debe pasarse por el registro rdi(dil).
   call printchP2_C
 
   ;restaurar el estado de los registros que se han guardado en la pila.
   pop r15
   pop r14
   pop r13
   pop r12
   pop r11
   pop r10
   pop r9
   pop r8
   pop rdi
   pop rsi
   pop rdx
   pop rcx
   pop rbx
   pop rax

   mov rsp, rbp
   pop rbp
   ret
   

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Esta subrutina se da hecha. NO LA PODEIS MODIFICAR.
; Leer una tecla y retornar el carácter asociado (al) sin 
; mostrarlo por pantalla, llamando a la función getchP2_C.
; 
; Variables globales utilizadas:	
; Ninguna
; 
; Parámetros de entrada: 
; Ninguno
; 
; Parámetros de salida: 
; (c) : rax(al) : Carácter leído desde el teclado.
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
getchP2:
   push rbp
   mov  rbp, rsp
   ;guardamos el estado de los registros del procesador porque
   ;las funciones de C no mantienen el estado de los registros.
   push rbx
   push rcx
   push rdx
   push rsi
   push rdi
   push r8
   push r9
   push r10
   push r11
   push r12
   push r13
   push r14
   push r15
   
   mov rax, 0
   ; Cuando llamamos a la función getchP2_C desde ensamblador, 
   ; retorna sobre el registro rax(al) el carácter leído
   call getchP2_C
 
   ;restaurar el estado de los registros que se han guardado en la pila.
   pop r15
   pop r14
   pop r13
   pop r12
   pop r11
   pop r10
   pop r9
   pop r8
   pop rdi
   pop rsi
   pop rdx
   pop rcx
   pop rbx
   
   mov rsp, rbp
   pop rbp
   ret 


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Mostrar los valores de la matriz (t), recibida como parámetro, en la
; pantalla, dentro del tablero en las posiciones correspondientes.
; Recorrer toda la matriz por filas de izquierda a derecha y de arriba a abajo.
; Para recorrer la matriz en ensamblador el índice va de 0 (posición [0][0])
; a 24 (posición [4][4]) con incrementos de 1 porque los datos son de
; tipo char(BYTE) 1 byte, y para cada elemento de la matriz:
; Posicionar el cursor en el panel llamando a la subrutina gotoxyP2.
; La posición inicial del cursor es la fila 10 de la pantalla (fila 0
; de la matriz), columna 12 de la pantalla (columna 0 de la matriz).
; Mostrar los caracteres de cada posición de la matriz (t)
; llamando a la subrutina printchP2.
; Actualizar la columna (colScreen) de 4 en 4 y al cambiar de fila
; (rowScreen) de 2 en 2.
; Mostrar los movimientos que quedan por hacer (m), recibidos como parámetro,
; dentro del tablero en la fila 21, columna 28 de la pantalla.
;
; Variables globales utilizadas:
; Ninguno
;
; Parámetros de entrada:
; rdi(rdi): (t): Dirección de la matriz donde guardamos las fichas del juego.
; rsi(si) : (m): Movimientos que quedan para ordenar las fichas.
;
; Parámetros de salida:
; Ninguno
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
updateBoardP2:
   push rbp
   mov  rbp, rsp
   ;guardar el estado de los registros que se modifican en esta 
   ;subrutina y que no se utilizan para devolver valores.  
   push rax
   push rbx
   push rcx
   push rdx
   push r8
   push r9
   push r10
   push rdi
   push rsi
   
   mov rcx, rdi		;direccion  de la matriz
   mov edx, esi		;moviminetos que quedan para ordenar
   mov eax, 10		;posicion inicial fila
   mov ebx, 12		;posicion inicial columna
   mov r8d, 0		;contador columnas
   mov r9d, 0		;contador filas
   
   ;recorrer los valores de la matriz
   matrix_loop_row:
	mov ebx, 12
	mov r8d, 0		;reiniciar contador columnas
	
   matrix_loop_col:
	
	mov edi, eax	;posicion fila
	mov esi, ebx	;posicion columna
	
	call gotoxyP2
	
	mov r10b, [rcx]		;caracter
	mov dil, r10b
	
	call printchP2
	
	add ebx, 4		;cambiar columna
	inc rcx			;siguiente posicion memoria
	inc r8d
	
	cmp r8d, DimMatrix
	jl matrix_loop_col
	
	add eax, 2		;cambiar fila
	inc r9d
	
	cmp r9d, DimMatrix
	jl matrix_loop_row
   
   ;print movimientos restantes
   mov eax, 21
   mov ebx, 28
   
   mov edi, eax		;posicion fila
   mov esi, ebx		;posicion columna
   
   call gotoxyP2
   
   mov dil, dl		;movimientos restantes
   add dil, "0"
   call printchP2
      
   updateBoardP2_end:
   
   pop rsi
   pop rdi
   pop r10
   pop r9
   pop r8
   pop rdx
   pop rcx
   pop rbx
   pop rax
   ;restaurar el estado de los registros que se han guardado en la pila.
   
   mov rsp, rbp
   pop rbp
   ret


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Posicionar el cursor en la pantalla, dentro del tablero, en función de
; la variable (p), recibida como parámetro.
; Para calcular la posición del cursor en pantalla (rowScreen) y
; (colScreen) utilizar estas fórmulas:
; rowScreen=10+(p/DimMatrix)*2
; colScreen=12+(p%DimMatrix)*4
; Para posicionar el cursor llamar a la subrutina gotoxyP2.
;
; Variables globales utilizadas:
; Ninguno
;
; Parámetros de entrada:
; rdi(rdi): (p): Posición del cursor en la matriz (tiles).
;
; Parámetros de salida:
; Ninguno
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
posCurScreenP2:
   push rbp
   mov  rbp, rsp
   ;guardar el estado de los registros que se modifican en esta 
   ;subrutina y que no se utilizan para devolver valores.  
   push rax
   push rbx
   push rcx
   push rdx
   
   mov eax, edi
   mov ecx, DimMatrix
   xor edx, edx
   div ecx		;eax/ecx - eax cociente edx resto
   
   ;rows
   imul eax, 2
   add eax, 10
   mov edi, eax
   
   ;cols
   imul edx, 4
   add edx, 12
   mov esi, edx
   
   call gotoxyP2
   
   
   posCurScreenP2_end:   
    pop rdx
    pop rcx
    pop rbx
    pop rax
    
   ;restaurar el estado de los registros que se han guardado en la pila.
   
   mov rsp, rbp
   pop rbp
   ret
   

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Mover el cursor en la dirección indicada por la variable (c), recibida
; como parámetro ('i':arriba, 'k':bajo, 'j':izquierda o 'l':derecha).
; Actualizar la posición (p), recibida como parámetro, controlando que
; no salga del tablero y devolver el valor actualizado.
;
; No debe posicionarse el cursor en la pantalla.
;
; Variables globales utilizadas:
; Ninguno
;
; Parámetros de entrada:
; rdi(dil): (c): Caracter leído de teclar.
; rsi(esi): (p): Posición del cursor en la matriz tiles.
;
; Parámetros de salida:
; rax(rax): (p): Posición del cursor en la matriz tiles.
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
moveCursorP2:
   push rbp
   mov  rbp, rsp 
   ;guardar el estado de los registros que se modifican en esta 
   ;subrutina y que no se utilizan para devolver valores.  
   push rbx
   push rcx
   push rdx
   
   mov eax, esi
   mov ecx, DimMatrix
   xor edx, edx
   
   div ecx		;eax/ecx - eax fila edx columna
   
   ;elegir direccion
   cmp dil, "i"
   je move_up
   
   cmp dil, "k"
   je move_down
   
   cmp dil, "j"
   je move_left
   
   cmp dil, "l"
   je move_right
   
   ;input incorrecto
   jmp no_move
   
   ;mover arriba
   move_up:
    cmp eax, 1
    jl no_move
    
    sub eax, 1
    imul eax, DimMatrix
    add eax, edx		;rax - parametro de salida
    
    jmp moveCursorP2_end
    
   ;mover abajo
   move_down:
    cmp eax, DimMatrix-1
    jge no_move
   
    add eax, 1
    imul eax, DimMatrix
    add eax, edx			;rax - parametro de salida
   
    jmp moveCursorP2_end
   
   ;mover izquierda
   move_left:
    cmp edx, 1
    jl no_move
    
    sub edx, 1
    imul eax, DimMatrix
    add eax, edx			;rax - parametro de salida
   
    jmp moveCursorP2_end
    
   ;mover derecha
   move_right:
    cmp edx, DimMatrix-1
    jge no_move
    
    add edx, 1
    imul eax, DimMatrix
    add eax, edx			;rax - parametro de salida
    
    jmp moveCursorP2_end
    
   ;no moverse si sobrepasa limites
   no_move:
    mov eax, esi
    jmp moveCursorP2_end

   moveCursorP2_end:
   
   pop rdx
   pop rcx
   pop rbx
   ;restaurar el estado de los registros que se han guardado en la pila.
   
   mov rsp, rbp
   pop rbp
   ret


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Busca si el espacio en blanco está a la izquierda, a la derecha, arriba o abajo
; de la posición del cursor (p) en la matriz (t), recibidos como parámetro.
; No mirar si hay espacio, si la posición está fuera del tablero.
; Si la posición del espacio está junto a la posición del cursor
; actualizar la variable (spacePos) con la posición del espacio.
; Si no está junto a la posición del cursor (spacePos=SizeMatrix).
; Devolver (spacePos).
;
; Variables globales utilizadas:
; Ninguno
;
; Parámetros de entrada:
; rdi(rdi): (p): Posición del cursor en la matriz (tiles).
; rsi(rsi): (t): Dirección de la matriz donde guardamos las fichas del juego.
;
; Parámetros de salida:
; rax(rax): (spacePos): Posición del espacio dentro de la matriz.
;
; Esta función no se llama desde ensamblador.
; Hay una subrutina en ensamblador equivalente 'searchSpaceNextToP2',
; el paso de parámetros es equivalente.
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
searchSpaceNextToP2:
   push rbp
   mov  rbp, rsp
   ;guardar el estado de los registros que se modifican en esta 
   ;subrutina y que no se utilizan para devolver valores.               
   push rbx
   push rcx
   push rdx
   push r8
   push r9
   push rdi
   push rsi
   
   mov rbx, rsi		;posicion original memoria matriz
   
   mov rax, rdi
   mov ecx, DimMatrix
   xor edx, edx		;vaciar registro datos basura
   div ecx		;division eax/ecx - eax fila edx columna
   
   mov r8d, eax		;fila
   mov r9d, edx		;columna
   
   mov rax, SizeMatrix
   
   ;comprobar arriba
   look_up:
    cmp r8d, 0
    jle look_down
    
    ;comprobar espacio vacio
    add rbx, rdi
    mov dl, BYTE[rbx-DimMatrix]
    cmp dl, " "
    jne look_down
    
    ;cambiar poscion espacio
    mov rax, rdi
    sub eax, DimMatrix		;rax - parametro de salida
    
    jmp searchSpaceNextToP2_end
    
   ;comprobar abajo
   look_down:
    mov rbx, rsi
    add rbx, rdi
    
    cmp r8d, DimMatrix-1
    jge look_right
    
    mov dl, BYTE[rbx+DimMatrix]
    cmp dl, " "
    jne look_right
    
    ;cambair poscion espacio
    mov rax, rdi
    add eax, DimMatrix		;rax - parametro de salida
    
    jmp searchSpaceNextToP2_end
    
   ;comprobar derecha
   look_right:
    mov rbx, rsi
    add rbx, rdi 
    
    cmp r9d, DimMatrix-1
    jge look_left
    
    mov cl, BYTE[rbx+1]
    cmp cl, " "
    jne look_left
    
    ;cambiar poscion espacio
    mov rax, rdi
    add eax, 1		;rax - parametro de salida
    
    jmp searchSpaceNextToP2_end
    
   ;comprobar izquierda
   look_left:
    mov rbx, rsi
    add rbx, rdi
    
    cmp r9d, 0
    jle searchSpaceNextToP2_end
    
    mov cl, BYTE[rbx-1]
    cmp cl, " "
    jne searchSpaceNextToP2_end
    
    ;cambiar posicion espacio
    mov rax, rdi
    sub eax, 1		;rax - parametro de salida
   
  
   searchSpaceNextToP2_end:
    pop rsi
    pop rdi
    pop r9
    pop r8
    pop rdx
    pop rcx
    pop rbx
   ;restaurar el estado de los registros que se han guardado en la pila.
   
   mov rsp, rbp
   pop rbp
   ret


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Mover la ficha de la casilla donde está el cursor (p),
; recibida como parámetro, a la casilla donde se encuentra el espacio (spacePos),
; obtenida llamando la subrutina searchSpaceNextToP2.
;
; Si la casilla donde está el espacio (spacePos), está al lado
; (arriba, abajo, izquierda o derecha) de la casilla donde
; está el cursor (p) en la matriz (t) (spacePos!=SizeMatrix):
; - Mover la ficha donde está el cursor a la casilla donde está el espacio y
; poner el espacio en la casilla donde está el cursor, en la matriz (t).
; Si no, no realizar el movimiento y poner (status=2), recibida como parámetro.
;
; Devolver la variable (status).
;
; No se debe mostrar la matriz con los cambios, se realiza en updateBoardP2.
;
; Variables globales utilizadas:
;
;
; Parámetros de entrada:
; rdi (rdi): (p) : Posición del cursor en la matriz (tiles).
; rsi (rsi): (t) : Dirección de la matriz donde guardamos las fichas del juego.
; rdx (dl) : (status): Estado del juego.
;
; Parámetros de salida:
; rax (al) : (status): Estado del juego.
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;; 
moveTileP2:
   push rbp
   mov  rbp, rsp
   ;guardar el estado de los registros que se modifican en esta 
   ;subrutina y que no se utilizan para devolver valores.  
   push rbx
   push rcx
   push r8
   
   mov r8, rsi		;posicion memoria matriz
   
   ;comprobar espacio vacio
   call searchSpaceNextToP2
   
   cmp rax, SizeMatrix		;rax - posicion espacio
   je no_move_tile
   
   ;valores posiciones
   mov cl, BYTE[r8 + rdi]		;valor posicion del cursor
   
   mov r8, rsi
   mov bl, BYTE[r8 + rax]		;valor espacio vacio
   
   ;cambio de posiciones
   mov r8, rsi
   mov BYTE[r8 + rdi], bl
   
   mov r8, rsi
   mov BYTE[r8 + rax], cl

   mov al, dl		;rax - parametro de salida
   
   jmp moveTileP2_end
   
   ;no se mueve
   no_move_tile:
   mov al, 2		;rax - parametro de salida
   
   moveTileP2_end:
   pop r8
   pop rcx
   pop rbx
   ;restaurar el estado de los registros que se han guardado en la pila.
   
   mov rsp, rbp
   pop rbp
   ret


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Verificar si hemos terminado el juego.
; Comprobar si quedan movimientos (m>0). Si quedan movimientos, comprobar
; si la matriz (t) está ordenada (t[pos]<t[pos+1]).
; Para comprobar si la matriz está ordenada, recorrer toda la matriz (t)
; por filas de izquierda a derecha y de arriba abajo comparando cada posición
; (p) con la siguiente matriz (p+1).
; Si la posición (p) es mayor o igual que la posición (p+1) la matriz
; no está ordenada, indicarlo poniendo (sorted=0) y detener la búsqueda.
; Si la matriz está ordenada (sorted==1) poner (status=4) para indicar
; que se ha ganado, sino, (status=1) para seguir jugando.
; Si se han agotado los movimientos (m == 0), poner (status=3) por
; indicar que se ha perdido.
; Devolver (status).
;
; Variables globales utilizadas:
; Ninguno
;
; Parámetros de entrada:
; rdi (rdi): (tiles) : Dirección de la matriz donde guardamos las fichas del juego.
; rsi (rsi): (m)     : Movimientos que quedan para ordenar las fichas.
; rdx (dl) : (status): Estado del juego.
;
; Parámetros de salida:
; rax (al): (status): Estado del juego.
; 1: Continuamos jugando.
; 2: No se ha podido realizar el movimiento.
; 3: Pierdes, No quedan movimientos.
; 4: Ganas, todas las fichas están ordenadas.
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
checkEndP2:
   push rbp
   mov  rbp, rsp
   ;guardar el estado de los registros que se modifican en esta 
   ;subrutina y que no se utilizan para devolver valores.  
   push rbx
   push rcx
   push r8
   push r9
   push r10
   
   mov r8, 0		;contador elementos matriz
   mov r9, 1 		;contador elementos matriz +1
   mov r10, rdi		;posicion original memoria
   
   cmp rsi, 0
   jle no_moves_left
   
   matrix_loop:
   
    mov bl, BYTE[r10 + r8]		;valor posicion p
    
    mov r10, rdi
    mov cl, BYTE[r10 + r9]		;valor posicion p + 1
    
    cmp bl, cl
    jge matrix_not_ordered
   
    inc r8
    inc r9
   
    cmp r9, SizeMatrix-1
    jl matrix_loop
   
    mov al, 4
    jmp checkEndP2_end

   ;matriz no ordenada
   matrix_not_ordered:
    mov al, 1
    jmp checkEndP2_end
   
   ;no movimientos restantes
   no_moves_left:
    mov al, 3
    jmp checkEndP2_end
   
   
   checkEndP2_end:
   pop r10
   pop r9
   pop r8
   pop rcx
   pop rbx
   ;restaurar el estado de los registros que se han guardado en la pila. 
   
   mov rsp, rbp
   pop rbp
   ret


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Aquesta subrutina es dóna feta. NO LA PODEU MODIFICAR.
; Mostrar un missatge a sota del tauler segons el valor de la variable 
; (status) que rep com a paràmetre, cridant la funció printMessageP2_C().
; 
; Variables globals utilitzades:	
; Cap
; 
; Paràmetres d'entrada : 
; rdi (dil): (status): Estat del joc.
; 
; Paràmetres de sortida: 
; Cap
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
printMessageP2:
   push rbp
   mov  rbp, rsp
   ;guardem l'estat dels registres del processador perquè
   ;les funcions de C no mantenen l'estat dels registres.
   push rax
   push rbx
   push rcx
   push rdx
   push rsi
   push rdi
   push r8
   push r9
   push r10
   push r11
   push r12
   push r13
   push r14
   push r15
   
   ; Llamamos la función printMessageP2_C(status) desde ensamblador. 
   ; el parámetro (status) debe pasarse a través del registro rdi(dil).
   call printMessageP2_C
 
   ;restaurar el estado de los registros que se han guardado en la pila.
   pop r15
   pop r14
   pop r13
   pop r12
   pop r11
   pop r10
   pop r9
   pop r8
   pop rdi
   pop rsi
   pop rdx
   pop rcx
   pop rbx
   pop rax
   
   mov rsp, rbp
   pop rbp
   ret
   
   
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Esta subrutina se da hecha. NO PUEDE MODIFICARLA.
; Juego del 24-PUZZLE.
; Función principal del juego.
; Permite jugar al juego del 24-PUZZLE llamando a todas las funcionalidades.
;
; Pseudo-código:
; Mostrar el tablero de juego llamando a la función printBoardP2_C.
; Inicializar el estado del juego, (state=1).
; Inicializar los movimientos que se pueden realizar (muevas = 9).
; Actualizar el tablero de juego llamando a la subrutina updateBoardP2.
;
; Mientras (state==1) hacer:
;   Posicionar el cursor en el tablero llamando a la subrutina posCurScreenP2.
;   Leer una tecla (charac) llamando a la subrutina getchP2.
;   Según la tecla leída haremos lo siguiente:
;    - ['i','j','k' o 'l'] desplazar el cursor según la dirección
;      elegida llamando la subrutina moveCursorP2.
;    - [' '] Mover la ficha de la casilla donde está el cursor, a la 
;      casilla donde está el espacio llamando a la subrutina moveTileP2.
;      Si se puede hacer el movimiento (state!=2) decrementar
;      los movimientos que quedan (muevas).
;    - '<ESC>' (código ASCII 27) poner (state = 0) para salir.
;   Actualizar el tablero de juego llamando a la subrutina updateBoardP2.
;   Verificar si se han agotado los movimientos o el tablero está ordenado
;   llamando a la subrutina checkEndP2.
;   Mostrar un mensaje debajo del tablero según el valor de la
;   variable (state) llamando a la subrutina printMessageP2.
;   Si no se ha podido hacer movimiento (state == 2) poner
;   (state = 1) para continuar jugando.
; Fino mientras.
;
; Antes de salir, esperar a que se pulse una tecla llamando la subrutina
; getchP2 para terminar.
;
; Variables globales utilizadas:
; Ninguno
;
; Parámetros de entrada:
; rdi (rdi): (tiles): Dirección de la matriz donde guardamos las fichas del juego.
;
; Parámetros de salida:
; Ninguno
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;; 
playP2:
   push rbp
   mov  rbp, rsp
   ;guardar el estado de los registros que se modifican en esta 
   ;subrutina y que no se utilizan para devolver valores.  
   push rax
   push rbx
   push rdx
   push rdi
   push rsi
   push r8
   push r9
   push r10
   
   push rdi
   call printBoardP2_C   ;printBoard2_C();
   pop  rdi
   
   mov rcx,  rdi         ;tiles
   mov r8d,  24          ;long  pos = 24
   mov r9d,  0           ;long  spacePos = 0;
   mov bl,   1           ;char state = 1;
   mov r10w, 9           ;short moves = 9
  
   
   mov  si, r10w
   call updateBoardP2         ;updateBoardP2_C(tiles, moves);   
      
   playP2_While:
   cmp  bl, 1                 ;while (state == 1)
   jne  playP2_EndWhile       ;//Bucle principal.
      mov  rdi, r8;
      call posCurScreenP2     ;posCurScreenP2_C(pos); 
            
      call getchP2            ;getchP2_C()
      
      playP2_ReadKey_ijkl:
      cmp al, 'i'
      jl  playP2_ReadKey_Space;(charac>='i')
      cmp al, 'l'
      jg  playP2_ReadKey_Space;(charac<='l')
         mov  dil, al
         mov  rsi, r8
         call moveCursorP2    ;pos = moveCursorP2_C(charac, pos);
         mov  r8, rax
         jmp playP2_ReadKey_End
      playP2_ReadKey_Space:
      cmp al, ' '
      jne playP2_ReadKey_ESC  ;(charac==' ')
         mov  rdi, r8
         mov  rsi, rcx
         mov  dx, bx
         call moveTileP2      ;state = moveTileP2_C(pos, tiles, state);
         mov  bx, ax
         cmp  bx, 2           ;if (state != 2) {
         je  playP2_ReadKey_ESC
            dec r10w          ;moves--;
            jmp playP2_ReadKey_End
      playP2_ReadKey_ESC:
      cmp al, 27              ;if (charac==27)
      jne playP2_ReadKey_End
         mov bx, 0            ;state = 0  
      playP2_ReadKey_End:
      
      mov  rdi, rcx
      mov  rsi, r10
      call updateBoardP2      ;updateBoardP2_C(tiles, moves);
      mov  dl, bl
      call checkEndP2         ;state = checkEndP2_C(tiles,moves,state);
      mov  bx, ax
      mov  di, bx
      call printMessageP2     ;printMessageP2_C(state);
      cmp  bl, 2              ;if (state == 2) 
      jne playP2_While
         mov bx, 1            ;state = 1;
   jmp playP2_While
   playP2_EndWhile:

   call getchP2               ;getchP2_C();
   
   ;restaurar el estado de los registros que se han guardado en la pila.
   pop r10
   pop r9
   pop r8
   pop rsi
   pop rdi
   pop rdx
   pop rbx
   pop rax
   
   mov rsp, rbp
   pop rbp
   ret
