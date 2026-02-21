#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

// Colors for players
// Pieces are represented in strings (%s) and not as a character (%c) because it is more than 1 byte (3 bytes) for disk emoji
#define RED_PIECE    "\xF0\x9F\x94\xB4" // 🔴   Player
#define YELLOW_PIECE "\xF0\x9F\x9F\xA1" // 🟡   AI 
#define EMPTY_PIECE  "\xE2\x9A\xAA"     // ⚪   Represents Empty Space

#define RED "\x1b[31m"                  // Red text
#define YELLOW "\x1b[33m"               // Yellow text
#define GREEN   "\x1b[32m"              // Green text
#define BLUE    "\x1b[34m"              // BLUE text
#define MAGENTA "\x1b[35m"              // MAGENTA text
#define CYAN    "\x1b[36m"              // CYAN text
#define RESET "\x1b[0m"                 // Resets text color to original

#define ROW 6
#define COLUMN 7

void print_board(char* t[ROW][COLUMN]){                     //prints current state of the board
    printf("\n[%s][%s][%s][%s][%s][%s][%s]",t[0][0],t[0][1],t[0][2],t[0][3],t[0][4],t[0][5],t[0][6]);
    printf("\n[%s][%s][%s][%s][%s][%s][%s]",t[1][0],t[1][1],t[1][2],t[1][3],t[1][4],t[1][5],t[1][6]);
    printf("\n[%s][%s][%s][%s][%s][%s][%s]",t[2][0],t[2][1],t[2][2],t[2][3],t[2][4],t[2][5],t[2][6]);
    printf("\n[%s][%s][%s][%s][%s][%s][%s]",t[3][0],t[3][1],t[3][2],t[3][3],t[3][4],t[3][5],t[3][6]);
    printf("\n[%s][%s][%s][%s][%s][%s][%s]",t[4][0],t[4][1],t[4][2],t[4][3],t[4][4],t[4][5],t[4][6]);
    printf("\n[%s][%s][%s][%s][%s][%s][%s]",t[5][0],t[5][1],t[5][2],t[5][3],t[5][4],t[5][5],t[5][6]);
    printf(RED"\n  1   2   3   4   5   6   7  \n"MAGENTA);    // to differentiate the index numbers (visually)
}

void initialize_board(char* t[ROW][COLUMN]){                //initialize the board to white "empty" spaces ⚪
    for (int i=0;i<ROW;i++)
        for (int j=0;j<COLUMN;j++)
            t[i][j]=EMPTY_PIECE;
}

int number_of_empty_spaces(char *t[ROW][COLUMN]){      // returns 0 if number of empty spaces = 0 || otherwise 1
    for (int i=0;i<ROW;i++)
        for (int j=0;j<COLUMN;j++)
            if (!strcmp(t[i][j],EMPTY_PIECE))           // checks for empty spaces
                return 1;
    return 0;               // 0 if there is no empty space available
}

int check_for_empty_space_column(char* t[ROW][COLUMN],int chosen_column){   // returns 1 if there is space left to play in that given column || otherwise 0
    for (int i=0;i<ROW;i++)
        if (!strcmp(t[i][chosen_column],EMPTY_PIECE))                       // checks for empty spaces
                return 1;
    return 0;               // 0 if there is no empty space available
}

void gravity_simulation_for_column(char* t[ROW][COLUMN],int j,char* turn){         // disk "falls" into the "deepest hole" = replaces the last empty white disk with the player/ai move 
    int i=0;
    while (i<ROW && strcmp(t[i][j],EMPTY_PIECE)==0)
        i++;
    if (i==ROW-1 && strcmp(t[i][j],EMPTY_PIECE)==0)
        t[i][j]=turn;
    else
        t[i-1][j]=turn;
}

int user_input(){                                   // player input for a desired column
    int user_column;
    do{
        printf(YELLOW"\n\nInput a valid Column (between 1 and 7) : "MAGENTA);
        scanf("%d",&user_column);
    }while(!( user_column > 0 && user_column < 8 ));
    return user_column-1;
}

void Human_turn(char* t[ROW][COLUMN]){       // verifies the integrity of the human move and plays it if the column is valid
    int Human_move;
    do{
        Human_move=user_input();
    }while(check_for_empty_space_column(t,Human_move)==0);
    gravity_simulation_for_column(t,Human_move,RED_PIECE);
}

void AI_model_Easy(char* t[ROW][COLUMN]){           // Easy --> random behavior
    int ai_move;
    do{
        ai_move=rand()%7;                           // chooses a number from 1 to 7
    }while(check_for_empty_space_column(t,ai_move)==0);     // checks if the move in that column is legal (if not regenarate another number)
    gravity_simulation_for_column(t,ai_move,YELLOW_PIECE);
}

int winning_condition(char* t[ROW][COLUMN],char* turn){
    for (int i=0;i<ROW;i++){                            // check rows
        if (   !strcmp(t[i][0],turn)&&!strcmp(t[i][1],turn)&&!strcmp(t[i][2],turn)&&!strcmp(t[i][3],turn)
            || !strcmp(t[i][1],turn)&&!strcmp(t[i][2],turn)&&!strcmp(t[i][3],turn)&&!strcmp(t[i][4],turn)
            || !strcmp(t[i][2],turn)&&!strcmp(t[i][3],turn)&&!strcmp(t[i][4],turn)&&!strcmp(t[i][5],turn)
            || !strcmp(t[i][3],turn)&&!strcmp(t[i][4],turn)&&!strcmp(t[i][5],turn)&&!strcmp(t[i][6],turn)
            )
            return 1;
    }
    for (int j=0;j<COLUMN;j++){                            // check columns
        if (   !strcmp(t[0][j],turn)&&!strcmp(t[1][j],turn)&&!strcmp(t[2][j],turn)&&!strcmp(t[3][j],turn) 
            || !strcmp(t[1][j],turn)&&!strcmp(t[2][j],turn)&&!strcmp(t[3][j],turn)&&!strcmp(t[4][j],turn)
            || !strcmp(t[2][j],turn)&&!strcmp(t[3][j],turn)&&!strcmp(t[4][j],turn)&&!strcmp(t[5][j],turn)
            )
            return 1;
    }
    
    // check for diagonales (left to right)
    for (int i=0;i<ROW-3;i++)       // ROW-3 && COLUMN-3 because the others are dependent on these indexes for a win as in they can't form 4 diagonally on their own                          
        for (int j=0;j<COLUMN-3;j++)
            if ( !strcmp(t[i][j],turn) && 
                 !strcmp(t[i+1][j+1],turn) &&
                 !strcmp(t[i+2][j+2],turn) &&
                 !strcmp(t[i+3][j+3],turn))
                 return 1;
    
    // check for diagonales (right to left)   
    for (int i=0;i<ROW-3;i++)       // ROW-3 && COLUMN-3 because the others are dependent on these indexes for a win as in they can't form 4 diagonally on their own                          
        for (int j=COLUMN-1;j>COLUMN-5;j--)
            if ( !strcmp(t[i][j],turn) && 
                 !strcmp(t[i+1][j-1],turn) &&
                 !strcmp(t[i+2][j-2],turn) &&
                 !strcmp(t[i+3][j-3],turn))
                 return 1;
    return 0;
}

void connect_4_board(char* board[ROW][COLUMN]){
    
    do{
        printf(GREEN" \nHuman Turn :\n"MAGENTA);
        Human_turn(board);          // verifies the integrity of the human move
        print_board(board);
        if (!number_of_empty_spaces(board))  // early break incase a draw happens before the AI plays
            return ;
        if (winning_condition(board,RED_PIECE)){
            print_board(board);
            printf(BLUE"\n Human Victory ! \n"MAGENTA);
            return ;
        }
        printf(CYAN" \nAI Turn :\n"MAGENTA);
        
        AI_model_Easy(board);       // executes the requested difficulty
        print_board(board);         // shows the current state of the board
        if (winning_condition(board,YELLOW_PIECE)){
            print_board(board);
            printf(CYAN"\n AI Victory ! \n"MAGENTA);
            return ;
        }

    }while(number_of_empty_spaces(board));  
    
}

int main(){
    
    SetConsoleOutputCP(CP_UTF8);  // something to do with the windows.h library and displaying emojis ( colored disks)
    srand(time(NULL));   // Seed the random number generator with current time (to not get the same "random" results on every execution of the program)

    
    printf(MAGENTA"\nConnect 4\n"BLUE);
    char* t[ROW][COLUMN];
    initialize_board(t);
    print_board(t);
    
    connect_4_board(t);     // <<-- Game Loop/Logic

    printf(RESET RED"\n\nGame Finished\n"RESET);
    return 0;
}
/*
    Connect 4 Board Layout :
    printf("[%s][%s][%s][%s][%s][%s][%s]",t[0][0],t[0][1],t[0][2],t[0][3],t[0][4],t[0][5],t[0][6]);
    printf("[%s][%s][%s][%s][%s][%s][%s]",t[1][0],t[1][1],t[1][2],t[1][3],t[1][4],t[1][5],t[1][6]);
    printf("[%s][%s][%s][%s][%s][%s][%s]",t[2][0],t[2][1],t[2][2],t[2][3],t[2][4],t[2][5],t[2][6]);
    printf("[%s][%s][%s][%s][%s][%s][%s]",t[3][0],t[3][1],t[3][2],t[3][3],t[3][4],t[3][5],t[3][6]);
    printf("[%s][%s][%s][%s][%s][%s][%s]",t[4][0],t[4][1],t[4][2],t[4][3],t[4][4],t[4][5],t[4][6]);
    printf("[%s][%s][%s][%s][%s][%s][%s]",t[5][0],t[5][1],t[5][2],t[5][3],t[5][4],t[5][5],t[5][6]);
    printf(RED"\n  1   2   3   4   5   6   7  \n"MAGENTA);

*/