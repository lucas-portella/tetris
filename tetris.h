#ifndef TETRIS_H
#define TETRIS_H

typedef struct tetris Tetris;

typedef enum {
	LL_TYPE,
	RL_TYPE,
	SQR_TYPE,
    L_TYPE,
    Z_TYPE,
    IZ_TYPE
} BlockType;

typedef enum {
	CLOCKWISE_ROTATION,
	ANTICLOCKWISE_ROTATION,
    LEFT,
    RIGHT,
    DOWN
} Command;

Tetris* create_game ();
void end_game (Tetris* game);

int update (Tetris* game, Command);

void render (Tetris* game);

#endif
