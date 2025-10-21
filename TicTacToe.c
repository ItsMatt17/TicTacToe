#include <stdio.h>

#define INF 100000
#define max(a, b) (a > b ? a : b)
#define min(a, b) (a < b ? a : b)

typedef enum { 
    PLAYING,
    X_WIN,
    O_WIN, 
    DRAW,
}GameStatus;


typedef struct { 
    unsigned int x_board : 9;
    unsigned int o_board : 9;
    unsigned int board : 9;
    int turn; // x moves on 0, o moves on 1
} GameState;


static int winning_shapes[] = {
    0b000000111, 
    0b000111000,
    0b111000000,
    0b100100100,
    0b010010010,
    0b001001001,
    0b100010001,
    0b001010100
};


void render(GameState state){ 
    int x = state.x_board;
    int o = state.o_board;

    printf("\n");
    for (int i = 0; i < 9; i++){ 
        int mask = 1 << i;
        if ((state.board & mask) == 0) printf("%d\t", i + 1);
        else {
            char symbol = (x & mask) != 0 ? 'X' : 'O';
            printf("%c\t", symbol);
        }

        if(i % 3 == 2) printf("\n");
    }
}

int valid_move(GameState state, int i){ 
    return (state.board & (1 << i)) == 0;
}

GameState apply_move(GameState state, int i){ 
    int mask = 1 << i;
    if (state.turn == 0) return (GameState) {state.x_board | mask, state.o_board, (state.board | mask), 1};
    return (GameState) {state.x_board, state.o_board | mask, (state.board | mask), 0};
}

GameStatus is_full(GameState state){ 
    return (state.board & 0x1FF) == 0x1FF;
}

GameStatus is_win(GameState state){ 
    for(int i = 0; i < 8; i++){ 
        if((state.o_board & winning_shapes[i]) == winning_shapes[i]) return O_WIN;
        if((state.x_board & winning_shapes[i]) == winning_shapes[i]) return X_WIN;
    }
    return PLAYING; 
}

GameStatus status(GameState state){ 
    GameStatus has_won = is_win(state);
    if (has_won != PLAYING) return has_won;
    if (is_full(state)) return DRAW;
    return PLAYING;
}


int score(GameState state, int depth){ 
    GameStatus game_status = status(state);
    if (game_status == X_WIN) return -10 + depth;
    if (game_status == O_WIN) return 10 - depth;
    return 0;
}

// int max(int a, int b){ 
//     return a > b ? a : b;
// }
// int min(int a, int b){ 
//     return a < b ? a : b;
// }


// Maximizing corresponds to the turn # 
int minimax(GameState state, int depth, int max_depth){ 
    if (status(state) != PLAYING) return score(state, depth);
    if (depth == max_depth) return score(state, depth);

    int maximizing = state.turn;
    
    // MAXIMIZING (O's turn)
    if(maximizing){ 
        int max_val = -INF;
        for(int i = 0; i < 9; i++){ 
            if (!valid_move(state, i)) continue;
            GameState new_state = apply_move(state, i); 
            int eval = minimax(new_state, depth + 1, max_depth);
            max_val = max(eval, max_val);
        }
        return max_val;
    // MINIMIZING (X's turn)
    } else{

        int min_val = INF;
        for(int i = 0; i < 9; i++){ 
            if(!valid_move(state, i)) continue;
            GameState new_state = apply_move(state, i); 
            int eval = minimax(new_state, depth + 1, max_depth);
            min_val = min(eval, min_val);
        }

        return min_val;
    }
}
// TEST: 1, 5, 4, 6
GameState ai_move(GameState state, int max_depth){ 
    int best_move = -INF;
    int best_index = 0;
    for (int i = 0; i < 9; i++) { 
        if (!valid_move(state, i)) continue;
        GameState new_state = apply_move(state, i);
        int move_score = minimax(new_state, 1, max_depth);
        printf("\n%d", move_score);
        if (move_score > best_move){ 
            best_move = move_score;
            best_index = i;
        }
    }
    return apply_move(state, best_index);
}

GameState human_move(GameState state){ 

    while(1){ 
        int idx = 0;
        
        printf("\nIt is currently X's turn. Enter an index: ");
        scanf("%d", &idx);

        while(!valid_move(state, idx - 1)){ 
            printf("\nThe index used is invalid, please try again Player (X): ");
            scanf("%d", &idx);
        }

        return apply_move(state, idx - 1);
    }
}

void clear(){ 
    printf("\e[1;1H\e[2J");
}

int replay(void){ 
    char input = 'z';
    printf("\nTry again? (Y/N) ");
    scanf(" %c", &input); // Space is needed between ' %c' for new line character buffer errors (no I don't understand why)
    return (input == 'y' || input == 'Y');
}

void game(void){ 
    GameState state = {0};
    while(1){ 
        clear();
        render(state);
        if(status(state) != PLAYING) break;

        if (state.turn == 0) state = human_move(state);
        else state = ai_move(state,  10);
    }
    switch(status(state)){
        case O_WIN : printf("\nO has won!"); break;
        case X_WIN : printf("\nX has won!"); break;
        case DRAW : printf("\nThere has been a draw"); break;
        case PLAYING : printf("\nSomething really went wrong"); break;
    }

}

int main(void){ 
    
    do {
        game();
    } while(replay());
    
}

