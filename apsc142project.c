// APSC 142 Engineering Programming Project Starter Code
// Copyright Sean Kauffman 2024

// don't forget to update your project configuration to select "Emulate terminal in the output console"

// Make sure to include all relevant libraries
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// colours.h contains functions to change text colour and read single characters without requiring an enter
#include "colours.h"
// defines.h contains useful definitions to keep your code readable
#include "defines.h"
// map.h, game.h, and ghost.h contain prototypes of functions you must implement
#include "map.h"
#include "game.h"
#include "ghost.h"

// These global variables must be used to store map information.
// Almost every function needs these variables, so keeping them as globals helps keep things organized.
// map is a pointer to a dynamically allocated map for displaying to the user
// dot_map is a pointer to a dynamically allocated map for keeping track of what dots are left
char *map = NULL, *dot_map = NULL;
// width and height store the width and height of map, NOT counting outer walls
int width, height;



/**
 * Main entry point into your program.
 * Make sure that main returns appropriate status codes depending on what
 * happens.  The codes you must use are:
 *   NO_ERROR when no error occurs
 *   ERR_NO_MAP when no map file is found
 *   ERR_NO_PACMAN when no pacman is found on the map
 *   ERR_NO_GHOSTS when fewer than 2 ghosts are found on the map
 *
 * Make sure that any allocated memory is freed before returning.
 * @return a status code
 */


int main(void) {
    //loading map and dotmap
    char * mapFile = {"map.txt"};
    map = load_map(mapFile, &width, &height);
    map = add_border();
    dot_map = load_dotmap();
    print_map();

    //finds coordinates for pacman and ghosts
    int pac_x, pac_y;
    int ghost_x[NUM_GHOSTS], ghost_y[NUM_GHOSTS];
    if(map == NULL) {
        return ERR_NO_MAP;
    }
    find_item(&pac_y, &pac_x, PACMAN, 0);
    for(int i=0; i < NUM_GHOSTS; i++){
        find_item(&ghost_y[i], &ghost_x[i], GHOST, i+1);
    }


    //while loop so code is always running
    while(1){
        update_map();
        char direction;
        //Check if the game is finished
        for (int i=0; i < NUM_GHOSTS; i++) {
            if (check_loss(pac_y, pac_x, ghost_y[i], ghost_x[i])) {
                printf("Sorry, you lose.");
                return NO_ERROR;
            }
            if (check_win(pac_y, pac_x, &ghost_y[i], &ghost_x[i])){
                printf("Congratulations! You Win!");
                return NO_ERROR;
            }
        }
        direction =getch();
        move_actor(&pac_y, &pac_x, direction, 1);
        //moves pacman in direction given from input user

        //updates both ghosts
        for(int i=0; i < NUM_GHOSTS; i++){
            //sets direction to each ghost
            update_map();
            //updates the dot-map
            char ghost_Direction = sees_pacman(pac_y, pac_x, ghost_y[i], ghost_x[i]);

            if (ghost_Direction == SEES_NOTHING){
                ghost_Direction = ghost_direction();
                //finds random direction given from random function
                move_actor(&ghost_y[i], &ghost_x[i], ghost_Direction, 0);
                //moves ghost in that direction

            }else if(ghost_Direction == EATING_PACMAN){
                //the game is lost
                //printf("Sorry, you lose.");
                //return NO_ERROR;
                if(check_loss(pac_y, pac_x, ghost_y[i], ghost_x[i])){
                    printf("Sorry, you lose.");
                    return NO_ERROR;
                }
                return ERR_NO_GHOSTS;
            }else {
                //moves ghost in ghost direction when it sees pacman
                move_actor(&ghost_y[i], &ghost_x[i], ghost_Direction, 0);


            }
        }
        //prints the new map
        print_map();

    }
}

