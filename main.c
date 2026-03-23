#include <stdio.h>
#include <unistd.h>
#include "tetris.h"

int main () {
	Tetris* game = create_game ();
    Command cmd;
    char c;
    

    do {
        usleep(500000);
        render (game);
        c = (char) getchar();
        switch (c) {
            case 'a':
                cmd = LEFT;
                break;
            case 's':
                cmd = DOWN;
                break;
            case 'd':
                cmd = RIGHT;
                break;
            case 'w':
                cmd = ANTICLOCKWISE_ROTATION;
                break;
            case 'e':
                cmd = CLOCKWISE_ROTATION;
                break;
            default:
               cmd = DOWN;
               break;
        }
    } while (update (game, cmd));   	
        

    end_game (game);
    
    game = NULL;

	return 0;
}
