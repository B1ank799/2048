#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "map.h"

int main(void){
    srand((unsigned int)time(NULL));

    add_random_tile();
    add_random_tile();
    print_map();
    char command;
    while (scanf(" %c",&command) == 1 && command != 'q'){
        bool moved = false;

        switch (command)
        {
        case 'w':
            moved = move_up();
            break;
        
        case 'a':
            moved = move_left();
            break;

        case 's':
            moved = move_down();
            break;

        case 'd':
            moved = move_right();
            break;

        default:
            continue;
        }

        if(moved) add_random_tile();

        print_map();
        printf("分数：%d\n\n",get_score());
        if(!can_move()){
            printf("无法继续移动，游戏结束!\n");
            break;
        }
    }
    
    return 0;
}