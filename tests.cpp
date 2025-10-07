
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include <stdio.h>

// make sure not to modify anything in this extern block
extern "C"{
#include "defines.h"
#include "map.h"
#include "ghost.h"
#include "game.h"
char *map = NULL, *dot_map = NULL;
int width, height;
}

/**
 * This file is where you should put your tests for your code.
 * Your code must have tests that execute at least 85% of the code in
 * required functions for you to get full marks for the project.
 * Make sure to check out the course videos on automated testing for
 * more information about how to write tests.
 */

void setup(void) {
    char * mapFile = {"map.txt"};
    map = load_map(mapFile, &width, &height);
    map = add_border();
    dot_map = load_dotmap();

}

void teardown(void) {
    free(map);
    free(dot_map);
}

/* tests for map.c */
TEST_SUITE_BEGIN("Map tests");

// tests for load_map
TEST_CASE("A test for load_map") {
    setup(); // this is required before the test case
    char *filename="map.txt";
    int map_height = 0, map_width = 0;

    char *map_data = load_map(filename, &map_height, &map_width);
    CHECK(map_data != NULL);
    CHECK(map_height > 0);
    CHECK(map_width > 0);
//    CHECK(0 == 0);
    teardown();
}

// tests for is_wall
TEST_CASE("A test for is_wall"){
    setup();
    //These are test cases for the is_wall function
        //Checking if the WALL and NOT_WALL function works properly at certain coordinates of the map
    CHECK(is_wall(0, 0) == WALL);
    CHECK(is_wall(1, 1) == NOT_WALL);

    teardown();
    //this is always required after a test case,ensures its clean compiled

}
// tests for move_actor
TEST_CASE("Test move_actor function") {
    setup(); // Setup before the test case
    int pacman_y=5, pacman_x=5;
    const int initial_x = pacman_x;
    const int initial_y = pacman_y; 
     // These are sample initial position for Pacman, helps us check
    char direction = RIGHT;
    int eat_dots = EAT_DOTS;

    // First we need to call the move_actor function and check the return value
    int move_result = move_actor(&pacman_y, &pacman_x, direction, eat_dots);

    if(move_result == MOVED_OKAY){
        CHECK(pacman_y == initial_y); // Check if Pacman's y-coordinate remains the same
        CHECK(pacman_x == initial_x+1); // Check if Pacman's x-coordinate moved.
    }
    

    //This is always required after a test case,ensures its clean compiled
    teardown();
}

TEST_SUITE_END();

/* tests for ghost.c */
TEST_SUITE_BEGIN("Ghost tests");

// Test case for sees_pacman function
TEST_CASE("Test sees_pacman function") {
    setup(); // Setup before the test case, this is always required before we CHECK

    // These are some sample positions so that we can test: Ghost position and Pacman position
    int ghost_y = 3, ghost_x = 3;
    int pacman_y = 5, pacman_x = 5;

    // Now we need to call the sees_pacman function and check the return value
    int result = sees_pacman(pacman_y, pacman_x, ghost_y, ghost_x);
    

    CHECK(result == 1); // We are checking if the Ghost sees Pacman: which it should in this case

    // Clean up after the test case
    teardown();
}

TEST_SUITE_END();

/* tests for game.c */
TEST_SUITE_BEGIN("Game tests");

// Test case for check_win function
TEST_CASE("Test check_win function") {  
    int pacman_y = 5, pacman_x = 5;  
    int ghosts_y[NUM_GHOSTS] = {3, 4};  
    int ghosts_x[NUM_GHOSTS] = {3, 4};  
  
    // Setup before the test case  
    setup();  
    //First we present full dotmap:
    printf("Some dots are still remaining");{ 
        int not_win = check_win(pacman_y, pacman_x, ghosts_y, ghosts_x);
        CHECK(not_win == KEEP_GOING);
    

    //Remove all Dots from DOTMAP:
    for(int i = 0; i< height; i++){
    for(int j =0; j < width; j++){
        int loc=(i*width) + j;
        if (map[loc]==DOT){
            dot_map[loc]=EMPTY;
            }
        }
    }
    
    printf("All dots have been eaten");
    int we_won = check_win(pacman_y, pacman_x, ghosts_y, ghosts_x);
    CHECK(we_won == YOU_WIN);
    // Clean up after the test case  
    teardown();  
}  


    // Clean up after the test case
    teardown();
}

// Test case for check_loss function
TEST_CASE("Test check_loss function") {
    setup(); // Setup before the test case, this is always required before we CHECK
    
    // Test case for check_loss function with multiple ghosts  
    int pacman_y = 5, pacman_x = 5;  
    int ghosts_y[NUM_GHOSTS] = {5, 6};  
    int ghosts_x[NUM_GHOSTS] = {5, 6};  
  
    printf("Pacman and ghost coordinates are the same");   
        int we_lost = check_loss(pacman_y, pacman_x, ghosts_y, ghosts_x);
        CHECK(we_lost == YOU_LOSE);
  
    printf("Pacman and ghost coordinates are different"); 
        int not_lost = check_loss(pacman_y, pacman_x, ghosts_y, ghosts_x + 1);
        CHECK(not_lost == KEEP_GOING);
    teardown();
}  




TEST_SUITE_END();