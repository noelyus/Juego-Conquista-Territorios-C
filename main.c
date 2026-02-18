#include <stdio.h>
#include <stdlib.h>

char** modificarMapa(char** mapa, int filas, int columnas){
char **tempF;
tempF = (char**) realloc(mapa, filas * sizeof(char*));
if (tempF != NULL)
{
    mapa = tempF;
    for (int i = 0; i < filas; i++)
    {
    char *TempC = (char*) realloc(mapa[i], columnas * sizeof(char));
    if (TempC != NULL)
    {
     mapa[i] = TempC;   
    }else{
       printf( "No se ha podido redimensionar\n");
       return mapa;
    } 
    }
}else{
    printf("No se ha podido redimensionar\n");
    return mapa;
}
for (int i = 0; i < filas; i++)
{
    for (int t = 0; t < columnas; t++)
    {
        if (mapa[i][t] != 'J' && mapa[i][t] != 'E')
        {
            mapa[i][t] = 'V';
        }
    }
}
return mapa;
}

int comprobarResultado(char ** mapa, int* ejercitoAmigo, int* EjercitoEnemigo, int filas, int columnas){
    int cuentaA = 0;
    int cuentaB = 0;
    int cuentaI = 0;
    for (int i = 0; i < filas *columnas; i++)
    {
    if (ejercitoAmigo[i] ==0)
    {
        cuentaA++; //Ponemos la cuenta de las casillas que el jugador tiene vacias
    }
    }
    for (int i = 0; i < filas; i++)
    {
        for (int t = 0; t < columnas; t++)
        {
         if(mapa[i][t] == 'J'){
            cuentaB++; //contamos las casillas que son propiedad del jugador
         }
        }
        
    }
    for (int i = 0; i < filas; i++)
    {
        for (int t = 0; t < columnas; t++)
        {
         if(mapa[i][t] == 'E'){
            cuentaI++; //contamos las casillas que son propiedad de la IA
         }
        }
        
    }
    if (cuentaA == 0)
    {
        return 1;
    }else if (cuentaA == filas *columnas){
        return -1;
    }
    if (cuentaB == (filas *columnas))
    {
        return 1;
    }else if (cuentaB == 0){
        return -1;
    }
    if (cuentaI == 0)
    {
        return 1;
    }
    return 0;
}

void TURNOJUGADOR(int* EjercitoAmigo, int* EjercitoEnemigo, char** mapa, int filas, int columnas){
int FilaOrigen, FilaDestino, ColumnaOrigen, ColumnaDestino;
int opcion;
while (1)
{
    opcion = 0;
    printf("Que le gustaria hacer capitan\n");
    printf("-------------------------------------\n");
    printf("                                     |\n");
    printf("1.MOVER TROPAS ENTRE LOS TERRITORIOS |\n");
    printf("                                     |\n");
    printf("2.CONQUISTAR TERRITORIOS             |\n");
    printf("                                     |\n");
    printf("3.DEJAR PASAR TU TURNO               |\n");
    printf("                                     |\n");
    printf("-------------------------------------\n");
    if (scanf("%d", &opcion) !=1||opcion > 3 || opcion < 0 )
    {
        printf("Seleccione una opcion valida por favor...\n");
        int c;
        while ((c = getchar()) != '\n' && c != EOF);  
        continue;
    }else{
        break;
    }
}

switch (opcion)
{
case 1:
while (1)
{
    printf("¿Sobre que fila le gustaria actuar capitan?\n");
    scanf("%d", &FilaOrigen);
    printf("Buena eleccion, sobre que columna le gustaria actuar\n");
    scanf("%d", &ColumnaOrigen);
    if (FilaOrigen >= 0 && FilaOrigen < filas && ColumnaOrigen >= 0 && ColumnaOrigen < columnas && EjercitoAmigo[FilaOrigen * columnas  + ColumnaOrigen ] > 1){//Condicion para comprobar que la casilla es del usuario y que es una casilla valida
        int punteroJ = FilaOrigen * columnas  + ColumnaOrigen;
        int FuerzaE;
        while (1)
        {
            FuerzaE = 0;
            printf("Cuantas tropas quieres mover de la casilla %d %d\n", FilaOrigen, ColumnaOrigen);
            printf("En esa casilla tienes uan fuerza de ejercito de %d\n", EjercitoAmigo[punteroJ]);
            if(scanf("%d", &FuerzaE) != 1 || FuerzaE >= EjercitoAmigo[punteroJ] || FuerzaE < 0){
            printf("Escriba una fuerza valida\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);  
            continue;
            }
            break;
        }
        while (1)
        {
            printf("A donde quieres mover las tropas\n");
            printf("Seleccione una fila de tu propiedad para mover las tropas\n");
            scanf("%d", &FilaDestino);
            printf("Seleccione una columna a donde mover las tropas\n");
            scanf("%d", &ColumnaDestino);
            if (FilaDestino >= 0 && FilaDestino < filas && ColumnaDestino >= 0 && ColumnaDestino < columnas && EjercitoAmigo[FilaDestino * columnas  + ColumnaDestino ] >= 1)
            {
                int punteroAt = FilaDestino * columnas  + ColumnaDestino;
                EjercitoAmigo[punteroJ] = EjercitoAmigo[punteroJ] - FuerzaE;
                EjercitoAmigo[punteroAt] = EjercitoAmigo[punteroAt] + FuerzaE;
                break;
            }else{
                printf("Seleccione una casilla valida...\n");
                int c;
                while ((c = getchar()) != '\n' && c != EOF);  
                continue;
            }
          
        }
        int g = 0;
        printf("¿Le gustaria mover mas tropas? Pulse 1 para mover mas tropas y pulse 2 para salir\n");
        if (scanf("%d", &g) != 1 || g > 2 || g <= 0)
        {
            printf("Seleccione una opcion valida\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);  
            continue;
        }else if (g == 1)
        {
            continue;    
        }else if (g == 2){
            break;
        }
    }else{
        printf("Esa no es una casilla valida...\n");
        int c;
        while ((c = getchar()) != '\n' && c != EOF); 
        continue;
    }
}
break;
case 2:
    while (1)
    {
        printf("¿Sobre que fila le gustaria actuar capitan?\n");
        scanf("%d", &FilaOrigen);
        printf("Buena eleccion, sobre que columna le gustaria actuar\n");
        scanf("%d", &ColumnaOrigen);
        if (FilaOrigen >= 0 && FilaOrigen < filas && ColumnaOrigen >= 0 && ColumnaOrigen < columnas && EjercitoAmigo[FilaOrigen * columnas  + ColumnaOrigen ] > 1) //Condicion para comprobar que la casilla es del usuario y que es una casilla valida
        {
            int punteroJ = FilaOrigen * columnas  + ColumnaOrigen;
            while (1) //bucle turno
            {
                printf("Seleccione una fila de al lado para moverte\n");
                scanf("%d",&FilaDestino);
                printf("Seleccione una columna de al lado para moverte\n");
                scanf("%d",&ColumnaDestino);
                if ((FilaDestino - FilaOrigen < -1 || FilaDestino - FilaOrigen > 1 || ColumnaDestino - ColumnaOrigen < -1 || ColumnaDestino - ColumnaOrigen > 1))//Condicion para comprobar que el usuario no se quiere saltar el mapa
                {
                    printf("Seleccione una casilla contigua Capitan...\n");
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);  
                    continue;
                }
            
                if (FilaDestino >= 0 && FilaDestino < filas && ColumnaDestino >= 0 && ColumnaDestino < columnas)//Condicion para comprobar que la casilla a la que se mueve el usuario es valida
                {
                    int punteroAt = FilaDestino * columnas + ColumnaDestino;
                    while(1){
                        int FuerzaE = 0;
                        printf("En la casilla de origen tienes un total de %d fuerza de ejercito\n", EjercitoAmigo[punteroJ]);
                        printf("Cuanta fuerza de ejercito quieres desplegar en la casilla %d %d cabe recordar que la fuerza minima en cada territorio es 1\n", FilaDestino, ColumnaDestino);
                        scanf("%d", &FuerzaE); 
                        if(EjercitoAmigo[punteroJ] - FuerzaE  >= 1){
                            EjercitoAmigo[punteroJ] = EjercitoAmigo[punteroJ] - FuerzaE;
                            EjercitoAmigo[punteroAt] = EjercitoAmigo[punteroAt] + FuerzaE;
                            if(EjercitoEnemigo[punteroAt] > 0){//Combate
                                if(EjercitoAmigo[punteroAt] - (EjercitoEnemigo[punteroAt] +1) < 1){
                                    printf("Jefe nuestras tropas han perdido la batalla\n");
                                    EjercitoAmigo[punteroAt] = 0;
                                    EjercitoEnemigo[punteroAt] = EjercitoEnemigo[punteroAt] - FuerzaE +1;
                                    mapa[FilaDestino][ColumnaDestino] = 'E';
                                    break;
                                }else if(EjercitoAmigo[punteroAt] - (EjercitoEnemigo[punteroAt] +1) >= 1){
                                    printf("Jefe nuestras tropas han ganado la batalla hemos ganado 3 fuerza de ejercito por experiencia\n");
                                    EjercitoEnemigo[punteroAt] = 0;
                                    EjercitoAmigo[punteroAt] = EjercitoAmigo[punteroAt] - EjercitoEnemigo[punteroAt] +3;
                                    mapa[FilaDestino][ColumnaDestino] = 'J';
                                    break;
                                }
                            }else{
                                EjercitoAmigo[punteroAt] = FuerzaE +2;
                                mapa[FilaDestino][ColumnaDestino] = 'J';
                                break;
                            }
                        }else{
                            printf("Seleccione una fuerza de ejercito valida\n");
                            int c;
                            while ((c = getchar()) != '\n' && c != EOF);
                            continue;
                        }
                    }break;
                }else{
                    printf("Seleccione una casilla valida capitan...\n");
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                    continue;
                };
            }
break;
        }else{
            printf("Seleccione una casilla valida capitan...\n");
            printf("Es posible que el numero de ejercitos en la casilla sea inferior a 1\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }
    }
break;
case 3:
break;
}
}

int turnoRival(char ** mapa, int* EjercitoEnemigo, int* EjercitoAmigo, int UltimoMovimiento, int filas, int columnas){//Voy a programar una Ia enemiga muy simple que vaya colocando enemigos en la misma columna
int FilaOrigen, FilaDestino, ColumnaOrigen, ColumnaDestino;
ColumnaDestino = 0;
ColumnaOrigen = 0;
FilaDestino = UltimoMovimiento +1;
int punteroAtaque = FilaDestino * columnas + ColumnaDestino;
if (FilaDestino < filas){
EjercitoEnemigo[punteroAtaque] = EjercitoEnemigo[punteroAtaque] +3;
if(EjercitoAmigo[punteroAtaque] > 0){//batalla
    if (EjercitoEnemigo[punteroAtaque] > EjercitoAmigo[punteroAtaque] +1)
    {
        printf("Capitan el enemigo ha conquistado nuestro territorio\n");
        EjercitoAmigo[punteroAtaque] = 0;
        EjercitoEnemigo[punteroAtaque] = (EjercitoEnemigo[punteroAtaque] +1) - EjercitoAmigo[punteroAtaque];
        mapa[FilaDestino][ColumnaDestino] = 'E';
        UltimoMovimiento = FilaDestino;
    }
    else {
        printf("Capitan hemos defendido el ataque del enemigo\n");
        EjercitoAmigo[punteroAtaque] = EjercitoAmigo[punteroAtaque]  -(EjercitoEnemigo[punteroAtaque] -2);
        EjercitoEnemigo[punteroAtaque] = 0;
        mapa[FilaDestino][ColumnaDestino] = 'J';
    }
}else{
    printf("Capitan nuestro rival ha conquistado la casilla %d %d\n", FilaDestino, ColumnaDestino);
    EjercitoEnemigo[punteroAtaque] = EjercitoAmigo[punteroAtaque] +3;
    mapa[FilaDestino][ColumnaDestino] = 'E';
    UltimoMovimiento = FilaDestino;
}
}
return UltimoMovimiento;
}
void mostrarMapa(char** mapa, int filas, int columnas){
    printf("- ");
    for(int a = 0; a < columnas; a++){
            printf("%d ", a);
        }
    printf("\n");
    for (int i = 0; i < filas; i++)
    {
        printf("%d ",i);
        for (int j = 0; j < columnas; j++)
        {   
            printf("%c ",*(*(mapa +i)+j));
        }
            printf("\n");
        }
};
char** crearmapa (int filas, int columnas){
while(1){
    int Mapasino = 0;
    char **mapa;
    printf("El Tamaño de mapa elejido es de %d filas y %d columnas \n", filas, columnas);
    printf("Creando mapa...\n");
    mapa = (char**) calloc(filas, sizeof(char *));
    for (int i = 0; i < filas; i++)
    {
        mapa[i] = (char*) calloc(columnas, sizeof(char));
    }
    printf("Rellenando mapa...\n");
    printf("- ");
    for(int a = 0; a < columnas; a++){
            printf("%d ", a);
        }
    printf("\n");
    for (int i = 0; i < filas; i++)
    {
        printf("%d ",i);
        for (int j = 0; j < columnas; j++)
        {   
            *(*(mapa +i)+j)= 'V';
            printf("%c ",*(*(mapa +i)+j));
        }
            printf("\n");
        }
    printf("Pulse 5 para guardar el mapa\n");
    printf("Pulse 1 para cambiar el tamaño del mapa\n");//añadir funcion para mostrar el resultado del mapa y luego preguntar si quiere cambiarlo
    scanf("%d", &Mapasino);
    if(Mapasino == 5){
        return mapa;
    }else if (Mapasino == 1){
          //Aqui se libera la memoria del mapa.
        for (int i = 0; i < filas; i++)
        {
       free(mapa[i]); 
        }
        free(mapa);
        return NULL;
    }else{
         printf("Pulse 5 para crear el mapa o 1 para volver a seleccionar el tamaño\n");
        continue;
    };
};
};
int main(){
    int MapaHorizontal = 0;
    int MapaVertical = 0;
    int Total = 0;
    char **mapa;
    int Pmenu = 0;
    int *EjercitoEnemigo; //los punteros ejercitos son arrays con el numero de casillas del mapa, en el que cada posicion del array guarda la cantidad de fuerza de ejercito en cada casilla deln jugador
    int *EjercitoAmigo;
    while (1){
        printf("Bienvenido al simulador de guerra...\n");
        printf("------------------MENU----------------\n");
        printf("1. JUGAR UNA PARTIDA                  |\n");
        printf("                                      |\n");
        printf("2. VER LAS REGLAS                     |\n");
        printf("                                      |\n");
        printf("3. SALIR                              |\n");
        printf("--------------------------------------\n");
        scanf("%d", &Pmenu);
        if(Pmenu == 2){
            while (1){
                printf("Las reglas del juego son muy simples...\n");
                printf("Primero seleccionaras el tamaño del mapa en filas y columnas");
                printf("Apareceras en la esquina inferior izquierda con 10 ejercitos y para conquistar territorios debes posicionarte encima de ellos\n");
                printf("puedes dividir tu numero de ejercitos por tus casillas conquistadas y cada ejercito puede hacer un movimiento\n");
                printf("Si en una casilla te encuentras un ejercito enemigo luchareis y ganara el mas fuerte. Los ejercitos defensores tienen un plus de daño\n");
                printf("Gana conquistando todo el mapa\n");
                printf("Pulse 1 para volver al menu\n");
                int dec = 0;
                scanf("%d", &dec);
                if (dec !=1)
                {
                    printf("Establezca una opcion valida\n");
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                    dec = 0;
                    continue;
                }else {
                    break;
                }
            }
            continue;
        }else if(Pmenu == 1){//en este siguiente apartado el usuario selecciona el tamaño del mapa.
            while (1){
                printf("Selecione el tamaño de columnas en el mapa minimo 3\n");
                scanf("%d", &MapaHorizontal);
                printf("Ahora debe seleccionar el tamaño de filas en el mapa minimo 3\n");
                scanf("%d", &MapaVertical);
                if (MapaHorizontal > 3 && MapaVertical > 3){
                    Total = MapaHorizontal * MapaVertical;
                    mapa = crearmapa (MapaVertical, MapaHorizontal);
                    if (mapa == NULL){
                    continue;
                    }else{
                    break;
                    }
                }else{
                    printf("Establece un tamaño valido para el mapa\n");
                    continue;
                }
            }
            printf("Bien ya hemos seleccionado el tamaño de nuestros futuros territorios...\n");
            printf("Al empezar dispondras de 10 ejercitos en la casilla de abajo a la izquierda del mapa.\n");
            //Bloque con la creacion de los ejercitos ----------------------------------
            EjercitoAmigo = (int*) calloc(Total, sizeof(int));
            EjercitoEnemigo = (int*) calloc(Total, sizeof(int));
            int CasillaInicio = Total - MapaHorizontal;
            *(EjercitoAmigo + CasillaInicio) = 10;
            *(*(mapa + MapaVertical - 1)) = 'J';
            for (int i = 0; i < MapaHorizontal; i++)
            {
                *(EjercitoEnemigo +i) = 5;
                *(*(mapa)+i) = 'E';
            }
            //Bloque con la creacion de los ejercitos --------------------------
            //Bloque partida-------------------------------
            int seguir = 1;
            int UltimoMovimiento = 0;
            while(seguir == 1){
            int resultado = 0;
            while(resultado == 0){
                mostrarMapa(mapa, MapaVertical, MapaHorizontal);
                TURNOJUGADOR(EjercitoAmigo, EjercitoEnemigo, mapa, MapaVertical, MapaHorizontal);
                mostrarMapa(mapa, MapaVertical, MapaHorizontal);
                printf("Es el turno de tu rival...\n");
                UltimoMovimiento = turnoRival(mapa, EjercitoEnemigo, EjercitoAmigo, UltimoMovimiento, MapaVertical, MapaHorizontal);
                resultado = comprobarResultado(mapa, EjercitoAmigo, EjercitoEnemigo, MapaVertical, MapaHorizontal);
            }
            if (resultado == 1)
            {
            printf("***********************GANADOR************************\n");
            printf("¿Te gustaria agrandar el mapa para seguir jugando? Pulse 1 para agrandar el mapa y pulse 2 para salir\n");
                while (1)
                {
                    int decisionF =0;
                    if(scanf("%d", &decisionF) != 1|| decisionF > 2 || decisionF < 1){
                        printf("Establezca una opcion correcta\n");
                        int c;
                        while ((c = getchar()) != '\n' && c != EOF);
                        decisionF = 0;
                        continue;
                    }else if (decisionF ==1){
                        while (1)
                        {
                            printf("Por favor seleccione el numero de filas nuevo del mapa\n");
                            scanf("%d", &MapaVertical);
                            printf("Por favor establece el nuevo tamaño de columnas en el mapa\n");
                            scanf("%d", &MapaHorizontal);
                            if (MapaHorizontal > 3 && MapaVertical > 3)
                            {
                                int Total = MapaHorizontal * MapaVertical;
                                mapa = modificarMapa(mapa, MapaVertical, MapaHorizontal);
                                int *TempA = (int*) realloc(EjercitoAmigo, Total * sizeof(int));
                                if (TempA != NULL)
                                {
                                    EjercitoAmigo = TempA;
                                }
                                int *TempB = (int*) realloc(EjercitoEnemigo, Total * sizeof(int));
                                if (TempB != NULL)
                                {
                                    EjercitoEnemigo = TempB;
                                }
                                seguir =1;
                                break;
                            }    
                        }break; 
                    }else if (decisionF == 2){
                        printf("Volviendo al menu...");
                        free(EjercitoAmigo);
                        free(EjercitoEnemigo);
                        for (int i = 0; i < MapaVertical; i++)
                        {
                        free(mapa[i]); 
                        }
                        free(mapa);
                        seguir = 0;
                        break;
                    }
                }
            }else if (resultado == -1) {
                printf("****************HAS PERDIDO************\n");
                printf("Volviendo al menu..........\n");
                free(EjercitoAmigo);
                free(EjercitoEnemigo);
                for (int i = 0; i < MapaVertical; i++)
                {
                free(mapa[i]); 
                }
                free(mapa);
                seguir = 0;
            }
        }
            //Bloque partida ------------------------------------
        }else if(Pmenu == 3){
            printf("Saliendo...\n");
            break;
        }else{
            printf("Por favor escriba una opcion valida\n");
            Pmenu = 0;
            int c;
            while ((c = getchar()) != '\n' && c != EOF);//limpio buffer de entrada para que el programa no se vuelva loco si pongo una d en vez de 3 por ejemplo
        }
    }
    //Aqui se liberan las memorias 
    free(EjercitoAmigo);
    free(EjercitoEnemigo);
    for (int i = 0; i < MapaVertical; i++)
    {
       free(mapa[i]); 
    }
    free(mapa);
};