// APSC 142 Engineering Programming Project Starter Code
// Copyright Sean Kauffman 2024

#include "defines.h"
#include "game.h"

extern char * map, * dot_map;
extern int height;
extern int width;


//NEW CODE HERE
int check_win(int pacman_y, int pacman_x, int ghosts_y[NUM_GHOSTS], int ghosts_x[NUM_GHOSTS]) {
    int count = 0;
    //makes sure the ghost is not on pacman
    for(int k= 0; k< NUM_GHOSTS; k ++){
        if(!(pacman_x == ghosts_x[k] && pacman_y == ghosts_y[k])){
        for(int i = 0; i< height; i++){
            for(int j =0; j < width; j++){
                if(dot_map[i*width + j] == DOT){
                    if (k == 0){
                        count ++;
                        //only counts it the first time it goes through the first loop
                        //loop is only used to check both ghosts are not on pacman
                    }
                }
            }
        }
        }
    }
    if (count < 1){
        return YOU_WIN;
    }else {
        return KEEP_GOING;
    }
}

int check_loss(int pacman_y, int pacman_x, int ghosts_y, int ghosts_x) {
    //for (int i = 0; i < NUM_GHOSTS; i++) {
        if (pacman_x == ghosts_x && pacman_y == ghosts_y) {
            return YOU_LOSE;
        }
    //}
        return KEEP_GOING;

}


