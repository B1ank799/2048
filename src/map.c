#include <stdio.h>
#include <stdlib.h>
#include "map.h"

int map[MAP_SIZE][MAP_SIZE] = {0};
static int total_score = 0;

void print_map(void){
    for(int r = 0; r < MAP_SIZE; r++){
        for(int c = 0;c < MAP_SIZE; c++){
            printf("%d\t",map[r][c]);
        }
        printf("\n");
    }
}

bool add_random_tile(void){
    //计算不为0的格子总数
    int cnt = 0;
    for(int r = 0; r < MAP_SIZE; r++){
        for(int c = 0;c < MAP_SIZE; c++){
            if(map[r][c]) cnt++;
        }
    }

    int empty_cnt = MAP_SIZE*MAP_SIZE - cnt;
    if(!empty_cnt) return false;
    //随机赋值
    int target = rand() % empty_cnt;
    int seen = 0;
    for(int r = 0; r < MAP_SIZE; r++){
        for(int c = 0;c < MAP_SIZE; c++){
            if(!map[r][c]){
                if(seen == target){
                    int val = (rand() % 10 < 9) ? 2 : 4;
                    map[r][c] = val;
                    return true;
                }
                seen++;
            }
        }
    }
    return false;
}

static bool merge_line(int line[MAP_SIZE]){
    bool changed = false;
    //拷贝不为0的临时数组
    int result[MAP_SIZE] = {0};
    int j = 0;
    for (int i = 0; i < MAP_SIZE; i++){
        if(line[i]){
            result[j]=line[i];
            j++;
        } 
    }
    //合并
    for (int i = 0; i < MAP_SIZE-1; i++){
        if(result[i] != 0 && result[i+1] == result[i]){
            result[i] *= 2;
            total_score += result[i];//计分
            result[i+1] = 0;
            i++;
        }
    }
    //二次压缩
    j = 0;
    for (int i = 0; i < MAP_SIZE; i++){
        if(result[i]){
            result[j] = result[i];
            j++;
        }
    }

    while (j < MAP_SIZE){
        result[j] = 0;
        j++;
    }
    //写回line
    for(int i = 0; i < MAP_SIZE; i++){
        if(line[i] != result[i]){
            changed = true;
        }
        line[i] = result[i];
    }
    
    return changed;
}

bool move_left(void){
    bool changed = false;
    for(int i = 0;i < MAP_SIZE;i++){
        if(merge_line(map[i])) changed = true;
    }
    return changed;
}

bool move_right(void){
    bool changed = false;
    for (int i = 0; i < MAP_SIZE; i++){
        //拷贝翻转数组
        int line[MAP_SIZE] = {0};
        for (int j = 0; j < MAP_SIZE; j++){
            line[j] = map[i][MAP_SIZE-j-1];
        }
        //合并
        if(merge_line(line)) changed = true;
        //翻转合并回原序列
        for (int j = 0; j < MAP_SIZE; j++){
            if(line[j] != map[i][MAP_SIZE-1-j]){
                map[i][MAP_SIZE-1-j] = line[j];
            }
        }
    }
    return changed;
}

bool move_up(void){
    bool changed = false;
    for(int i = 0; i < MAP_SIZE; i++){
        int line[MAP_SIZE] = {0};
        for (int j = 0; j < MAP_SIZE; j++){
            line[j] = map[j][i];
        }
        
        if(merge_line(line)) changed = true;
        for(int j = 0; j < MAP_SIZE; j++){
            if(line[j] != map[j][i]){
                map[j][i] = line[j];
            }
        }
    }
    return changed;
}

bool move_down(void){
    bool changed = false;
    for(int i = 0; i < MAP_SIZE; i++){
        int line[MAP_SIZE] = {0};
        for (int j = 0; j < MAP_SIZE; j++){
            line[j] = map[MAP_SIZE-1-j][i];
        }
        
        if(merge_line(line)) changed = true;
        for(int j = 0; j < MAP_SIZE; j++){
            if(line[j] != map[MAP_SIZE-1-j][i]){
                map[MAP_SIZE-1-j][i] = line[j];
            }
        }
    }
    return changed;
}

bool can_move(void){
    //有0节点
    for (int r = 0; r < MAP_SIZE; r++){
        for(int c = 0; c < MAP_SIZE; c++){
            if(!map[r][c]) return true;
        }
    }
    //左右可合并
    for (int r = 0; r < MAP_SIZE; r++){
        for(int c = 0; c < MAP_SIZE-1; c++){
            if(map[r][c] == map[r][c+1]) return true;
        }
    }
    //竖直方向
    for (int c = 0; c < MAP_SIZE; c++){
        for(int r = 0; r < MAP_SIZE-1; r++){
            if(map[r][c] == map[r+1][c]) return true;
        }
    }
    return false;
}

int get_score(void){
    return total_score;
}