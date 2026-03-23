#include "tetris.h"
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>

#define GAME_LENGTH 11
#define GAME_HEIGHT 20

#ifdef _WIN32
	#define CLEAR_SCREEN() system("cls");
#else
	#define CLEAR_SCREEN() system("clear");
#endif

#define wall_start(x) ((x)==0)
#define wall_end(x) ((x)==(GAME_LENGTH-1))

#define UNOCCUPIED 0
#define OCCUPIED 1
#define BLOCK 2

#define DEAD 0
#define ALIVE 1

#define FALSE 0
#define TRUE 1

struct tetris {
	int score;
	int game[GAME_HEIGHT][GAME_LENGTH];
    int can_spawn_block;
};

Tetris* create_game () {
    Tetris* game;
    
    game = (Tetris*) malloc (sizeof(Tetris));

    if (!game)
        return NULL;
   
    srand(time(NULL));
    game->score = 0;
    game->can_spawn_block = 1;
    for (int i = 0; i < GAME_HEIGHT; i++) {
        for (int j = 0; j < GAME_LENGTH; j++)
            game->game[i][j] = UNOCCUPIED;
    }

    return game;
}

void end_game (Tetris* game) {
    if (game) 
        free (game);
}

void render (Tetris* game) {
	if (game) {
		CLEAR_SCREEN();
		for (int i = 0; i < GAME_HEIGHT; i++) {
			for (int j = 0; j < GAME_LENGTH; j++) {
				if (wall_start(j))
					printf("|");
				if (game->game[i][j] == OCCUPIED)
					printf("[]");
				else if (game->game[i][j] == BLOCK)
                    printf("\033[32m[]\033[0m");
                else
					printf("  ");
                if (wall_end(j))
                    printf("|");
				if (j == GAME_LENGTH - 1)
					printf("\n");
			}
		}

		printf("+");
		for (int i = 0; i < GAME_LENGTH; i++)
			printf("--");
		printf("+\n");
		printf("SCORE: %d\n", game->score);
	}
}

int spawn_block (Tetris* game) {
    BlockType b = rand()%6;   

    if (!game)
        return DEAD;

    game->can_spawn_block = FALSE;

    switch (b) {
        case LL_TYPE:
            if (game->game[0][GAME_LENGTH/2] == OCCUPIED)
                return DEAD;
            else
                game->game[0][GAME_LENGTH/2] = BLOCK;
            if (game->game[1][GAME_LENGTH/2] == OCCUPIED)
                return DEAD;
            else
                game->game[1][GAME_LENGTH/2] = BLOCK;
            if (game->game[2][GAME_LENGTH/2] == OCCUPIED)
                return DEAD;
            else
                game->game[2][GAME_LENGTH/2] = BLOCK;
            if (game->game[2][GAME_LENGTH/2 - 1] == OCCUPIED)
                return DEAD;
            else
                game->game[2][GAME_LENGTH/2 - 1] = BLOCK;
            break; 

        case RL_TYPE:
            if (game->game[0][GAME_LENGTH/2] == OCCUPIED)
                return DEAD;
            else
                game->game[0][GAME_LENGTH/2] = BLOCK;
            if (game->game[1][GAME_LENGTH/2] == OCCUPIED)
                return DEAD;
            else
                game->game[1][GAME_LENGTH/2] = BLOCK;
            if (game->game[2][GAME_LENGTH/2] == OCCUPIED)
                return DEAD;
            else
                game->game[2][GAME_LENGTH/2] = BLOCK;
            if (game->game[2][GAME_LENGTH/2 + 1] == OCCUPIED)
                return DEAD;
            else
                game->game[2][GAME_LENGTH/2 + 1] = BLOCK;
            break;

        case SQR_TYPE:
            if (game->game[0][GAME_LENGTH/2 - 1] == OCCUPIED)
                return DEAD;
            else
                game->game[0][GAME_LENGTH/2 - 1] = BLOCK;
            if (game->game[0][GAME_LENGTH/2] == OCCUPIED)
                return DEAD;
            else
                game->game[0][GAME_LENGTH/2] = BLOCK;
            if (game->game[0][GAME_LENGTH/2 + 1] == OCCUPIED)
                return DEAD;
            else
                game->game[0][GAME_LENGTH/2 + 1] = BLOCK;
            if (game->game[1][GAME_LENGTH/2 - 1] == OCCUPIED)
                return DEAD;
            else
                game->game[1][GAME_LENGTH/2 - 1] = BLOCK;
            if (game->game[1][GAME_LENGTH/2 - 1] == OCCUPIED)
                return DEAD;
            else
                game->game[1][GAME_LENGTH/2] = BLOCK;
            if (game->game[1][GAME_LENGTH/2 + 1] == OCCUPIED)
                return DEAD;
            else
                game->game[1][GAME_LENGTH/2 + 1] = BLOCK;
            if (game->game[2][GAME_LENGTH/2 - 1] == OCCUPIED)
                return DEAD;
            else
                game->game[2][GAME_LENGTH/2 - 1] = BLOCK;
            if (game->game[2][GAME_LENGTH/2] == OCCUPIED)
                return DEAD;
            else
                game->game[2][GAME_LENGTH/2] = BLOCK;
            
            if (game->game[2][GAME_LENGTH/2 + 1] == OCCUPIED)
                return DEAD;
            else
                game->game[2][GAME_LENGTH/2 + 1] = BLOCK;
            break;

        case L_TYPE:
            if (game->game[0][GAME_LENGTH/2 - 2] == OCCUPIED)
                return DEAD;
            else
                game->game[0][GAME_LENGTH/2 - 2] = BLOCK;
            if (game->game[0][GAME_LENGTH/2 - 1] == OCCUPIED)
                return DEAD;
            else
                game->game[0][GAME_LENGTH/2 - 1] = BLOCK;
            if (game->game[0][GAME_LENGTH/2] == OCCUPIED)
                return DEAD;
            else
                game->game[0][GAME_LENGTH/2] = BLOCK;
            if (game->game[0][GAME_LENGTH/2 + 1] == OCCUPIED)
                return DEAD;
            else
                game->game[0][GAME_LENGTH/2 + 1] = BLOCK;
            if (game->game[0][GAME_LENGTH/2 + 2] == OCCUPIED)
                return DEAD;
            else
                game->game[0][GAME_LENGTH/2 + 2] = BLOCK;
           break;

        case Z_TYPE:
            if (game->game[0][GAME_LENGTH/2 - 1] == OCCUPIED)
                return DEAD;
            else
                game->game[0][GAME_LENGTH/2 - 1] = BLOCK;
            if (game->game[0][GAME_LENGTH/2] == OCCUPIED)
                return DEAD;
            else
                game->game[0][GAME_LENGTH/2] = BLOCK;
            if (game->game[1][GAME_LENGTH/2] == OCCUPIED)
                return DEAD;
            else
                game->game[0][GAME_LENGTH/2] = BLOCK;
            if (game->game[1][GAME_LENGTH/2 + 1] == OCCUPIED)
                return DEAD;
            else
                game->game[0][GAME_LENGTH/2 + 1] = BLOCK;
            break;

        case IZ_TYPE:
            if (game->game[0][GAME_LENGTH/2 + 1] == OCCUPIED)
                return DEAD;
            else
                game->game[0][GAME_LENGTH/2 + 1] = BLOCK;
            if (game->game[0][GAME_LENGTH/2] == OCCUPIED)
                return DEAD;
            else
                game->game[0][GAME_LENGTH/2] = BLOCK;
            if (game->game[1][GAME_LENGTH/2] == OCCUPIED)
                return DEAD;
            else
                game->game[1][GAME_LENGTH/2] = BLOCK;
             if (game->game[1][GAME_LENGTH/2 - 1] == OCCUPIED)
                return DEAD;
            else
                game->game[1][GAME_LENGTH/2 - 1] = BLOCK;
            break;
    }

    return ALIVE;
}

void transform_block_into_occupied (Tetris* game) {
    for (int i = 0; i < GAME_HEIGHT; i++) {
        for (int j = 0; j < GAME_LENGTH; j++) {
            if (game->game[i][j] == BLOCK)
                game->game[i][j] = OCCUPIED;
        }             
    }
}

void check_score (Tetris* game) {
    if (!game)
        return;

    for (int i = 0; i < GAME_HEIGHT; i++) {
        int all_occupied = TRUE;
        for (int j = 0; j < GAME_LENGTH; j++) {
            if (game->game[i][j] == UNOCCUPIED)
                all_occupied = FALSE;
        }

        if (all_occupied) {
            game->score += 10;
            for (int k = i; k > 0; k --) {
                for (int j = 0; j < GAME_LENGTH; j++)
                    game->game[k][j] = game->game[k-1][j];
            }
            for (int j = 0; j < GAME_LENGTH; j++)
                game->game[0][j] = UNOCCUPIED;
        }

    }
}

int can_move_left (Tetris* game) {
    
    if (!game)
        return FALSE;

    for (int i = 0; i < GAME_HEIGHT; i++) {
        for (int j = 0; j < GAME_LENGTH; j++) {
            if (game->game[i][j] == BLOCK) {
                if (j == 0)
                    return FALSE;
                else {
                    if (game->game[i][j-1] == OCCUPIED)
                        return FALSE;
                }
            }
        }
    }

    return TRUE;
}

int can_move_down (Tetris* game) {
    
    if (!game)
        return FALSE;

    for (int i = 0; i < GAME_HEIGHT; i++) {
        for (int j = 0; j < GAME_LENGTH; j++) {
            if (game->game[i][j] == BLOCK) {
                if (i == GAME_HEIGHT - 1)
                    return FALSE;
                else {
                    if (game->game[i + 1][j] == OCCUPIED)
                        return FALSE;
                }
            }
        }
    }

    return TRUE;
}

int can_move_right (Tetris* game) {
    if (!game)
        return FALSE;

    for (int i = 0; i < GAME_HEIGHT; i++) {
        for (int j = GAME_LENGTH - 1; j >= 0; j--) {
            if (game->game[i][j] == BLOCK) {
                if (j == GAME_LENGTH - 1)
                    return FALSE;
                if (game->game[i][j+1] == OCCUPIED)
                    return FALSE;
            }
        }
    }

    return TRUE;
}

void move_down (Tetris* game) {
    if (!game)
        return;

    for (int i = GAME_HEIGHT - 1; i >= 0; i--) {
        for (int j = 0; j < GAME_LENGTH; j++) {
            if (game->game[i][j] == BLOCK) {
                game->game[i][j] = UNOCCUPIED;
                game->game[i+1][j] = BLOCK;
            }
        }
    }
}

void move_left (Tetris* game) {
    if (!game)
        return;

    for (int i = 0; i < GAME_HEIGHT; i++) {
        for (int j = 1; j < GAME_LENGTH; j++) {
           if (game->game[i][j] == BLOCK) {
            game->game[i][j] = UNOCCUPIED;
            game->game[i][j-1] = BLOCK;
           }
        }
    }
}

void move_right (Tetris* game) {
    if (!game)
        return;

   for (int i = 0; i < GAME_HEIGHT; i++) {
        for(int j = GAME_LENGTH - 1; j >= 0; j--) {
            if (game->game[i][j] == BLOCK) {
                game->game[i][j] = UNOCCUPIED;
                game->game[i][j+1] = BLOCK;
            }
        }
   }
}

int update (Tetris* game, Command c) {
    if (!game)
        return DEAD;

    if (game->can_spawn_block)
        return spawn_block(game);

    switch (c) {
        case CLOCKWISE_ROTATION:
            break;

        case ANTICLOCKWISE_ROTATION:
            break;

        case LEFT:
            if (can_move_left (game))
                move_left (game);
            if (can_move_down (game))
                move_down (game);
            else {
                transform_block_into_occupied (game);
                check_score (game);
                game->can_spawn_block = TRUE;
            }
            break;

        case RIGHT:
            if (can_move_right (game))
                move_right (game);
            if (can_move_down (game))
                move_down (game);
            else {
                transform_block_into_occupied (game);
                check_score (game);
                game->can_spawn_block = TRUE;
            }
            break;

        case DOWN:
            if (can_move_down (game))
                move_down (game);
            else {
                transform_block_into_occupied (game);
                check_score (game);
                game->can_spawn_block = TRUE;
            }
            break;

         default:
            if (can_move_down (game))
                move_down (game);
            else {
                transform_block_into_occupied (game);
                check_score (game);
                game->can_spawn_block = TRUE;
            }
            break;
    }

    return ALIVE;
}
