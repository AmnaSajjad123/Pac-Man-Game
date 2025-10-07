// APSC 142 Engineering Programming Project Starter Code
// Copyright Sean Kauffman 2024

#include <stdlib.h>
#include <stdio.h>

#include "defines.h"
#include "colours.h"
#include "map.h"

extern char *map, *dot_map;
extern int width, height;


//x is the pointer to x cordinate
//y is the pointer to y cordinate
int move_actor(int * y, int * x, char direction, int eat_dots) {
    int clear_path;

    //checks the is wall function that returns -  if a character is a wall
    if (direction == LEFT) {
        clear_path = is_wall(*y, *x - 1);
    } else if (direction == RIGHT) {
        clear_path = is_wall(*y, *x + 1);
    } else if (direction == UP) {
        clear_path = is_wall(*y - 1, *x);
    } else if (direction == DOWN) {
        clear_path = is_wall(*y + 1, *x);
    } else {
        return MOVED_INVALID_DIRECTION;
    }


    //if there is a wall - the actor cannot move
    if (clear_path == YES_WALL) {
        return MOVED_WALL;
        //if there is a wall then true
    }else if (clear_path == NOT_WALL)
        //if there isn't a wall


        //if the character is able to eat dots(pacman) then remove the dot from the dot map and update that place on the displayed map
        if (eat_dots) {
            dot_map[(*y) * (width + *x)] = EMPTY;
            map[(*y * width) + *x] = dot_map[(*y) * (width + *x)];

        }else if(map[(*y * width) + *x] == GHOST && dot_map[(*y * width) + *x] == EMPTY){
            map[(*y * width) + *x] = EMPTY;
            //if it is the GHOST - then the dot map should not change

        }else if(map[(*y * width) + *x] == GHOST && dot_map[(*y * width) + *x] == DOT){
            map[(*y * width) + *x] = DOT;
        };


        //changes the x and y of the actor according to the user input
        if(direction == LEFT) {
            if (*x == 0) { return MOVED_INVALID_DIRECTION; }
            *x = *x - 1;
        } else if (direction == RIGHT) {
            if (*x == (width)) {
                return MOVED_INVALID_DIRECTION;
            }
            *x = *x + 1;
        } else if (direction == UP) {
            if (*y == 0) { return MOVED_INVALID_DIRECTION; }
            //up is -1 because the map is reading downwards
            *y = *y - 1;
        } else if (direction == DOWN) {
            if (*y == (height)) {
                return MOVED_INVALID_DIRECTION;
            }
            *y = *y + 1;
        }


        //updates map to move the pacman or ghost to new x and y
        if (eat_dots){
            map[(*y*width) + *x]=PACMAN;
        }else {
            map[(*y * width) + *x] = GHOST;
        }
        return MOVED_OKAY;

    }


char update_map(){
    //updates the dot-map according to the new map
    for(int i = 0; i< height; i++){
        for(int j =0; j < width; j++){
            int loc=(i*width) + j;
            if (map[loc]==DOT){
                dot_map[loc]=DOT;
                //makes the dot map equal to the map
            }else if(map[loc] == EMPTY || map[loc]== PACMAN) {
                dot_map[loc] = EMPTY;
            }else if(map[loc] == GHOST){
                dot_map[loc] = dot_map[loc];
            }
        }
    }
}

int is_wall(int y, int x) {
    //checks if there is a wall
    if (map[y*width +x] == WALL){
        return YES_WALL;
    }else{
        return NOT_WALL;
    }

}


char * load_map(char * filename, int *map_height, int *map_width) {
    FILE * mapFile = fopen(filename, "r");
    if(mapFile == NULL) {
        printf("Map file not found\n");
        return NULL;
    }
    char * tempP = NULL;
    char * mapData = malloc(1*sizeof(char));
    if(mapData == NULL){
        fclose(mapFile);
        printf("memory allocation failed\n");
        return NULL;
    }
    char tempChar;
    *map_height = 1;
    int mapCount = 0;
    while(1){
        tempChar = getc(mapFile);
        if(tempChar == EOF){
            break;
        }
        if(tempChar =='\n'){
            *map_height += 1;
        } else if(tempChar != ' '){
            mapData[mapCount] = tempChar;
            mapCount++;
            tempP = realloc(mapData, (mapCount+1)*sizeof(char));
            if(tempP == NULL){
                free(mapData);
                fclose(mapFile);
                return NULL;
            }
            mapData = tempP;
            tempP = NULL;
        }
    }
    fclose(mapFile);
    *map_width = mapCount / *map_height;
    return mapData;
}


char * load_dotmap(){
    //used intially to create the dot map
    int mapCount = height*width;
    dot_map=malloc(mapCount* sizeof(char));
    if (dot_map == NULL){
        printf("memory allocation failed\n");
    }
    //turns the dot map into a 1D array
    for(int i = 0; i< height; i++){
        for(int j =0; j < width; j++){
            int loc=(i*width) + j;
            //makes the dotmap equal to the map except when it's a ghost or pacman
            if (map[loc]==DOT || map[loc] == GHOST){
                dot_map[loc]=DOT;
                //when there's a ghost it replaces it with a dot
            }else if(map[loc] == EMPTY || map[loc]== PACMAN) {
                //while if it's pacman it replaces it with an empty spot
                dot_map[loc] = EMPTY;
            }else{
                dot_map[loc] = WALL;
            }
        }
    }
    return dot_map;
    }


char * add_border(){

    int new_height = height + 2;
    int new_width = width + 2;

    //make a new char to hold the border. Old map isn't large enough
    char* new_map = malloc(new_height * new_width * sizeof(char));

    //Loop over new Maps Size
    for (int i = 0; i < new_height; i++) {
        for (int j = 0; j < new_width; j++) {
            if (i < 1 || i >= new_height-1 || j < 1 || j >= new_width-1) {
                //If we meet conditions, i.e. we are at the Edge of the Map, we add Wall
                new_map[i*new_width + j] = WALL;
            } else {
                //Otherwise copy original map into New Map.
                //We adjust i,j with -1,-1 to account for the old size of the map.
                new_map[i*new_width + j] = map[(i-1)*width + (j-1)];
            }
        }
    }
    //Updating the dimens to new maps dimens.
    //Or else our print is not correct.
    height=new_height;
    width=new_width;
    return new_map;
}




void print_map(){
    for(int i = 0; i< height; i++){
        for(int j =0; j < width; j++){
            printf("%c  ", map[(i*width) + j]);
        }
        printf("\n");
    }
}


//not used
void print_dotmap(){
    //just for debugging purposes.
    for(int i = 0; i< height; i++){
        for(int j =0; j < width; j++){
            printf("%c  ", dot_map[(i*width) + j]);
        }
        printf("\n");
    }
}

void find_item(int * y, int * x, char item, int num){
    //num represents which item it is looking for 0 for pacman, 1 for ghost 1, 2 for ghost 2
    if (num == 0 || num == 1) {
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                if (map[(i * width) + j] == item) {
                    //sets pointers equal to items y and x
                    *y = i;
                    *x = j;
                    return;
                    //ends function instantly after finding item
                }
            }
        }
    }else if(num == 2) {
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                if (map[(i * width) + j] == item) {
                    //sets pointers equal to items y and x
                    *y = i;
                    *x = j;
                }
            }
        }
        //continues to look for the item even after its found (when num indicates its ghost 2)
        //when the ghost 1 is found it is replaced by the coordinates of ghost 2
        return;

    }


}
