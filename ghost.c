// APSC 142 Engineering Programming Project Starter Code
// Copyright Sean Kauffman 2024

#include "defines.h"
#include "ghost.h"
#include "map.h"
#include <stdlib.h>
//so random function will work
extern int height;
extern int width;

char sees_pacman(int pacman_y, int pacman_x, int ghost_y, int ghost_x) {
    if(pacman_x == ghost_x && pacman_y == ghost_y){
        return EATING_PACMAN;
    }
    //uses a for statement to loop through every place left of / right of/ up/ down the ghost. If there is a wall then the loop instantly ends, if there isn't the direction is returned
    for(int i=0; i< width - ghost_x; i++) {
        // i = the remaining places right of Ghost
        if (is_wall(ghost_y, ghost_x + i) != YES_WALL) {
            if (ghost_x + i == pacman_x && ghost_y == pacman_y) {
                return RIGHT;
            }
        }else{
            i= 100;
        }
    }
    for (int i=0; i< ghost_x ; i++) {
        //i = the remaining places left of Ghost
        if (is_wall(ghost_y, ghost_x - i) != YES_WALL) {
            //checks left
            if (ghost_x - i == pacman_x && ghost_y == pacman_y) {
                return LEFT;
            }
        }else{
            i=100;
        }
    }
    for (int i=0; i< ghost_y; i++) {
        //i = remaining places above the ghost
        if (is_wall(ghost_y - i, ghost_x) != YES_WALL) {
            //checks up
            if (ghost_y - i == pacman_y && ghost_x == pacman_x) {
                return UP;
            }
        }else{
            i=100;
        }
    }
    for (int i=0; i< height - ghost_y ; i++) {
        //i = remaining places below the ghost
            if(is_wall(ghost_y+i, ghost_x )!= YES_WALL) {
                //checks down
                if (ghost_y + i == pacman_y && ghost_x == pacman_x) {
                    return DOWN;
                }
            }else{
                i=100;
            }

    }
    return SEES_NOTHING;
}

//NEW FUNCtiON
char ghost_direction(){
    //finds a random number for pacman
    int randomNum = rand() % 4;
    char direction;
    if (randomNum == 0){
        direction = LEFT;
    }else if(randomNum == 1){
        direction = RIGHT;
    }else if(randomNum ==2 ){
        direction = UP;
    }else if(randomNum == 3){
        direction = DOWN;
    }
    return direction;
}
///////////////////////////////////////////////////