// libraries
#include <stdio.h>
#include <windows.h>
#include <conio.h>
#include <stdlib.h>
#include <time.h>


//global variables

const int xmax = 30;
const int ymax = 18;
struct coordinates
{
    int x;
    int y;
};

struct coordinates head;
struct coordinates headprevious;
struct coordinates fruit;
struct coordinates bodysegments[100];
char direction;
int snakelength = 0;
int score = 0;
// functions


void move()
{
    char key;
    headprevious.x = head.x;
    headprevious.y = head.y;
    if (kbhit()) 
    {
        key = getch();
    }
    if(key == 'p')
    {
        while(1)
        {
            if(kbhit())
            {
                break;
            }
            Sleep(30);
        }
    }
    switch(direction)
    {
        case 'w':
            switch(key)
            {
                case 'a':
                    direction = key;
                    break;
                case 'd':
                    direction = key;
                    break;
            }
            break;
        case 'a':
            switch(key)
            {
                case 'w':
                    direction = key;
                    break;
                case 's':
                    direction = key;
                    break;
            }
            break;

        case 's':
            switch(key)
            {
                case 'a':
                    direction = key;
                    break;
                case 'd':
                    direction = key;
                    break;
            }
            break;
        case 'd':
            switch(key)
            {
                case 'w':
                    direction = key;
                    break;
                case 's':
                    direction = key;
                    break;
            }
            break;
    }
    switch (direction)
    {
        case 'w':
            head.y--;
            break;
        case 'a':
            head.x--;
            break;
        case 's':
            head.y++;
            break;
        case 'd':
            head.x++;
            break;
    
    }
    if(snakelength>0)
    {
        bodysegments[0].x = headprevious.x;
        bodysegments[0].y = headprevious.y;
        for(int i = snakelength - 1 ; i > 0 ; i--)
        {
            bodysegments[i].x = bodysegments[i-1].x;
            bodysegments[i].y = bodysegments[i-1].y;
        }
    }
    if(head.x ==xmax )
    {
        head.x = 1;
    } 
    else if(head.y == ymax)
    {
        head.y = 1;
    }
    else if(head.x == 0)
    {
        head.x = xmax-1;
    }
    else if(head.y == 0)
    {
        head.y = ymax-1;
    }
    for(int i = snakelength -1 ; i > 0 ; i--)
    {
        if(bodysegments[i].x ==xmax )
        {
            bodysegments[i].x = 1;
        } 
        else if(bodysegments[i].y == ymax)
        {
            bodysegments[i].y = 1;
        }
        else if(bodysegments[i].x == 0)
        {
            bodysegments[i].x = xmax-1;
        }
        else if(bodysegments[i].y == 0)
        {
            bodysegments[i].y = ymax-1;
        }
    }

}
void draw()
{
    int print = 0;
    for(int x = 0 ; x < xmax + 1; x++)
    {
        printf("-");
    }
    printf("\n");
    for(int y = 1 ; y < ymax ; y++)
    {
        printf("|");
        for(int x = 1 ; x < xmax ; x++)
        {
            print = 0;
            if(head.x == x && head.y == y)
            {
                printf("0");
                print = 1;
            }
            else if(fruit.x ==x && fruit.y == y)
            {
                printf("*");
                print = 1;
            }
            else if(snakelength>0)
            {
                for(int i = 0 ; i < snakelength ; i++)
                {
                    if(bodysegments[i].x == x && bodysegments[i].y == y)
                    {
                        printf("o");
                        print = 1;
                        break;
                    }
                }
            }

            if(print == 0)
            {

                printf(" ");
            }
        }
        printf("|");
        printf("\n");
    }


    for(int x = 0 ; x < xmax + 1 ; x++)
    {
        printf("-");
    }
    printf("\nScore: %d\nPress \"P\" to Pause the game.", score);
}

int gameover()
{
    // if(head.x == 0 || head.x == xmax || head.y == 0 || head.y == ymax)
    // {
    //     return 1;
    // }
    for(int i = 0 ; i < snakelength ; i++)
    {
        if(bodysegments[i].x == head.x && bodysegments[i].y == head.y)
        {
            return 1;
        }
    }
    return 0;
}

void newfruit()
{
    if(head.x == fruit.x && head.y == fruit.y)
    {
        score++;
        snakelength++;
        if(snakelength == 1)
        {
            snakelength++;
        }
        int flag;
        while(1)
        {
            flag = 0;
            fruit.x = (rand() % (xmax-2) +1);
            fruit.y = (rand() % (ymax -2) +1);
            for(int i = 0 ; i < snakelength ; i++)
            {
                if(fruit.x == bodysegments[i].x && fruit.y == bodysegments[i].y)
                {
                    flag = 1;
                    break;
                }
            }
        if(flag == 0)
        {
            break;
        }
        }
    }

}

int SnakeGame()
{
    system("color 0F");
    srand(time(NULL));
    head.x = xmax / 2 ;
    head.y = ymax / 2 ;
    fruit.x = xmax / 2;
    fruit.y = ymax / 2 -3;
    char key;
    system("cls");
    draw();
    printf("\nWelcome to Snake Xansia!\n");
    printf("Controls: \n\"w\" : UP \n\"a\" : LEFT \n\"s\" : DOWN \n\"d\" : RIGHT\n\"P\" : PAUSE\n\n\n");
    while(1) 
    {
        if (kbhit()) 
        {
            key = getch();
            if (key == 'w' || key == 'a' || key == 'd' )
            {
                direction = key;
                break;
            }
        }
    }
    while(1)
    {
        system("cls");
        draw();
        move();
        newfruit();
        if(gameover() == 1)
        {
            break;
        }


        Sleep(10);
    }
    printf("\nGame Over!!!\n");
    return score;





    return score;
}

int main()
{
    printf("score is %d", SnakeGame());
    return 0;
}