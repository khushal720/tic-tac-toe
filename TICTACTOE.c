#include <stdio.h>
#include <stdlib.h>
#include <time.h>

char board[3][3];

int xWins = 0;
int oWins = 0;
int draws = 0;


// 1. Reset Board
void resetBoard()
{
    char num = '1';

    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            board[i][j] = num++;
        }
    }
}


// 2. Display Board
void displayBoard()
{
    printf("\n");

    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            printf(" %c ", board[i][j]);

            if(j < 2)
                printf("|");
        }

        printf("\n");

        if(i < 2)
            printf("---|---|---\n");
    }

    printf("\n");
}


// 3. Player Move
void playerMove(char symbol)
{
    int position, row, col;

    while(1)
    {
        printf("Player %c, enter position (1-9): ", symbol);

        if(scanf("%d", &position) != 1)
        {
            printf("Invalid input! Enter a number.\n");

            int ch;
            while((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        if(position < 1 || position > 9)
        {
            printf("Invalid position! Try again.\n");
            continue;
        }

        row = (position - 1) / 3;
        col = (position - 1) % 3;

        if(board[row][col] == 'X' ||
           board[row][col] == 'O')
        {
            printf("Position already occupied!\n");
            continue;
        }

        board[row][col] = symbol;
        break;
    }
}


// 4. Computer Move
void computerMove()
{
    int position, row, col;

    printf("\nComputer is thinking...\n");

    while(1)
    {
        position = rand() % 9 + 1;

        row = (position - 1) / 3;
        col = (position - 1) % 3;

        if(board[row][col] != 'X' &&
           board[row][col] != 'O')
        {
            board[row][col] = 'O';

            printf("Computer selected position: %d\n", position);

            break;
        }
    }
}


// 5. Check Winner
int checkWinner()
{
    for(int i = 0; i < 3; i++)
    {
        if(board[i][0] == board[i][1] &&
           board[i][1] == board[i][2])
            return 1;
    }

    for(int j = 0; j < 3; j++)
    {
        if(board[0][j] == board[1][j] &&
           board[1][j] == board[2][j])
            return 1;
    }

    if(board[0][0] == board[1][1] &&
       board[1][1] == board[2][2])
        return 1;

    if(board[0][2] == board[1][1] &&
       board[1][1] == board[2][0])
        return 1;

    return 0;
}


// 6. Check Draw
int checkDraw()
{
    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            if(board[i][j] != 'X' &&
               board[i][j] != 'O')
                return 0;
        }
    }

    return 1;
}


// 7. Display Scoreboard
void displayScoreboard()
{
    printf("\n========== SCOREBOARD ==========\n");

    printf("Player X Wins : %d\n", xWins);
    printf("Player O Wins : %d\n", oWins);
    printf("Total Draws   : %d\n", draws);

    printf("================================\n");
}


// 8. Play Game
char playGame(int mode)
{
    char player = 'X';

    resetBoard();

    printf("\nGame Started!\n");

    for(int turn = 0; turn < 9; turn++)
    {
        displayBoard();

        if(player == 'X')
        {
            playerMove('X');
        }
        else
        {
            if(mode == 1)
                computerMove();
            else
                playerMove('O');
        }

        if(checkWinner())
        {
            displayBoard();

            if(mode == 1)
            {
                if(player == 'X')
                    printf("\nYOU WIN!\n");
                else
                    printf("\nCOMPUTER WINS!\n");
            }
            else
            {
                printf("\nPLAYER %c WINS!\n", player);
            }

            return player;
        }

        if(checkDraw())
        {
            displayBoard();

            printf("\nMATCH DRAW!\n");

            return 'D';
        }

        if(player == 'X')
            player = 'O';
        else
            player = 'X';
    }

    return 'D';
}


// 9. Display Main Menu
void displayMenu()
{
    printf("\n================================\n");
    printf("          TIC TAC TOE\n");
    printf("================================\n");

    printf("1. Play Against Computer\n");
    printf("2. Play With 2 Players\n");
    printf("3. View Scoreboard\n");
    printf("4. Exit\n");

    printf("================================\n");
}


// 10. Main Function
int main()
{
    int choice;
    char result;

    srand(time(NULL));

    while(1)
    {
        displayMenu();

        printf("Enter your choice: ");

        if(scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Enter a number.\n");

            int ch;
            while((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        switch(choice)
        {
            case 1:

                printf("\nYou are X, Computer is O.\n");

                result = playGame(1);

                if(result == 'X')
                    xWins++;

                else if(result == 'O')
                    oWins++;

                else
                    draws++;

                displayScoreboard();

                break;


            case 2:

                printf("\nPlayer X vs Player O\n");

                result = playGame(2);

                if(result == 'X')
                    xWins++;

                else if(result == 'O')
                    oWins++;

                else
                    draws++;

                displayScoreboard();

                break;


            case 3:

                displayScoreboard();

                break;


            case 4:

                printf("\nThanks for playing!\n");

                return 0;


            default:

                printf("\nInvalid choice! Try again.\n");
        }
    }

    return 0;
}