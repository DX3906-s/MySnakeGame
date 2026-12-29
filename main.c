#include<stdio.h>
#include "raylib.h"
#include<time.h>
#include<stdlib.h>


#define block 20
#define snakeBody 9.0f

Sound sou;
Music miu;

typedef enum { DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT }Direction;

typedef enum { EASY, NORMAL, HARD }Difficulty;

typedef struct {
    bool game_begin;
    bool game_over;
    bool game_replay;
    float moveTimer;
    float moveInerval;
    Vector2 SnakeHead[405];
    Vector2 food;
    Direction next_dir;
    Direction dir;
    Difficulty dif;
    int length;
    int score;
    int sco;
    int best;
    
}GameState;


//load
int LoadBest(void) {
    FILE* fp = fopen("save.txt", "rb");
    if (!fp)return 0;
    int v = 0;
    fread(&v, sizeof(int), 1, fp);
    fclose(fp);
    return v;
}

//save
void SaveBest(int* v) {
    FILE* fp = fopen("save.txt", "wb");
    if (!fp)return;
    fwrite(v, sizeof(int), 1, fp);
    fclose(fp);
}

//spawnfood
void SpawnFood(GameState* state) {

    for (int tries = 0;tries < 1000;tries++) {
        Vector2 p;
        p.x = 200.0f + (float)(rand() % 20) * block;
        p.y = 100.0f + (float)(rand() % 20) * block;

        int onSnake = 0;
        for (int i = 0;i < state->length;i++) {
            if (state->SnakeHead[i].x == p.x && state->SnakeHead[i].y == p.y) {
                onSnake = 1;
                break;
            }
        }
        if (!onSnake) {
            state->food = p;
            return;
        }
    }
}
int MoveSnake(GameState* state);

int MoveSnake(GameState* state) {
    Vector2 newHead = state->SnakeHead[0];
    int bac = -1;

    //Head movement
    if (state->dir == DIR_DOWN)  newHead.y += block;
    if (state->dir == DIR_UP)    newHead.y -= block;
    if (state->dir == DIR_LEFT)  newHead.x -= block;
    if (state->dir == DIR_RIGHT) newHead.x += block;


    //hit wall
    if (newHead.x < 200 || newHead.x>580 || newHead.y < 100 || newHead.y>480)return bac;

    //hit body
    for (int i = 1;i < state->length-1;i++) {
        if (state->SnakeHead[i].x == newHead.x &&
            state->SnakeHead[i].y == newHead.y)return bac;
    }
   
    //eat food
    int eaten = 0;
    if (newHead.x == state->food.x && newHead.y == state->food.y) {
        if (state->length < 400){
            state->length++;
            state->score+=state->sco;
            PlaySound(sou);
        }
        eaten = 1;
    }

    //body movement
    for (int i = state->length - 1;i > 0;i--) {
        state->SnakeHead[i] = state->SnakeHead[i - 1];
    }
    state->SnakeHead[0] = newHead;

    if (eaten)SpawnFood(state);

    //newHead
    state->SnakeHead[0] = newHead;

    return 0;
}

void update(GameState* state) {

    if (IsKeyPressed(KEY_O))
    {
		if (IsMusicStreamPlaying(miu))
		{
			PauseMusicStream(miu);
		}
		else
		{
			ResumeMusicStream(miu);
		}
    }

    //game IsOver
    if (state->game_over) {
        if (IsKeyPressed(KEY_R)) {
            int keepBest = state->best;
            GameState fresh = { 0 };
            *state = fresh;
            state->best = keepBest;

            state->length = 3;
            state->dir = DIR_RIGHT;
            state->next_dir = DIR_RIGHT;
            state->SnakeHead[0] = (Vector2){ 380,280 };
            state->SnakeHead[1] = (Vector2){ 360,280 };
            state->SnakeHead[2] = (Vector2){ 340,280 };
			state->dif = NORMAL;
			state->sco = 5;
            state->score = 0;
            state->moveTimer = 0.0f;
            state->moveInerval = 0.2f;
            state->game_over = false;
            SpawnFood(state);

        }

		//Game Difficulty

        return;
    }

	
	//choose difficulty
	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
	{
		if (CheckCollisionPointRec(GetMousePosition(), (Rectangle) { 40, 160, 100, 40 }))
		{
			state->dif = EASY;
			state->sco = 1;
		}
		if (CheckCollisionPointRec(GetMousePosition(), (Rectangle) { 40, 260, 150, 40 }))
		{
			state->dif = NORMAL;
			state->sco = 5;
		}
		if (CheckCollisionPointRec(GetMousePosition(), (Rectangle) { 40, 360, 100, 40 }))
		{
			state->dif = HARD;
			state->sco = 10;
		}
	}

	if (state->dif == EASY)
	{
		state->moveInerval = 0.3f;
	}
	else if (state->dif == NORMAL)
	{
		state->moveInerval = 0.2f;
	}
	else if (state->dif == HARD)
	{
		state->moveInerval = 0.1f;
	}

//pressed button -> button over
    if (CheckCollisionPointRec(GetMousePosition(), (Rectangle) { 40, 460, 100, 40 }) && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        state->game_begin = true;
    }


    //control code
    if (state->game_begin) {
        if (IsKeyPressed(KEY_W) && state->dir != DIR_DOWN)  state->next_dir = DIR_UP;
        if (IsKeyPressed(KEY_S) && state->dir != DIR_UP)    state->next_dir = DIR_DOWN;
        if (IsKeyPressed(KEY_A) && state->dir != DIR_RIGHT) state->next_dir = DIR_LEFT;
        if (IsKeyPressed(KEY_D) && state->dir != DIR_LEFT)  state->next_dir = DIR_RIGHT;

        //timer
        state->moveTimer += GetFrameTime();
        if (state->moveTimer >= state->moveInerval) {
            state->moveTimer = 0.0f;
            state->dir = state->next_dir;
            if (MoveSnake(state) == -1) {
                state->game_over = true;
                if (state->score > state->best) {
                    state->best = state->score;
                    SaveBest(&state->best);
                }
                return;
            }
        }
    }
}


void draw(const GameState* state) {
    BeginDrawing();
    ClearBackground(BLACK);
    //best score
    DrawText(TextFormat("BEST SCORE:%d", state->best), 10, 40, 20, WHITE);

    for (int i = 0;i <= block;i++) {
        DrawLine(200, 100 + i * block, 600, 100 + i * block, (Color) { 80, 80, 80, 255 });
        DrawLine(200 + i * block, 100, 200 + i * block, 500, (Color) { 80, 80, 80, 255 });
    }

	DrawText("version:1.0.1", 680, 580, 20, WHITE);
	


    if(!state->game_begin)
    {
		DrawText("Press \'O\' to Close Music", 10, 65, 20, WHITE);


        DrawRectangleLines(40, 460, 100, 40, RED);
        DrawText("PLAY", 43, 463, 36, WHITE);

        //
        DrawRectangleLines(40, 360, 100, 40, RED);
        DrawText("HARD", 43, 363, 36, WHITE);

        //
        DrawRectangleLines(40, 260, 150, 40, RED);
        DrawText("NORMAL", 43, 263, 36, WHITE);

        //
        DrawRectangleLines(40, 160, 100, 40, RED);
        DrawText("EASY", 43, 163, 36, WHITE);

    }
    else {
        //score
        DrawText(TextFormat("Score:%d", state->score), 10, 10, 20, WHITE);

        //head
        float centerX = state->SnakeHead[0].x + block / 2.0f;
        float centerY = state->SnakeHead[0].y + block / 2.0f;
        DrawCircleV((Vector2){centerX,centerY}, snakeBody, GREEN);

        //food
        DrawCircleV((Vector2){state->food.x+20/2.0f,state->food.y+block/2.0f}, snakeBody - 1, YELLOW);

        //body
        for (int j = 1;j < state->length;j++) {
            float bodyX = state->SnakeHead[j].x + block / 2.0f;
            float bodyY = state->SnakeHead[j].y + block / 2.0f;
            DrawCircleV((Vector2) { bodyX, bodyY }, snakeBody-1, DARKGREEN);
        }

    }

    if (state->dif == EASY)
    {
        DrawText("EASY", 43, 163, 36, GRAY);
    }
    else if (state->dif == NORMAL)
    {
        DrawText("NORMAL", 43, 263, 36, GRAY);
    }
    else if (state->dif == HARD)
    {
        DrawText("HARD", 43, 363, 36, GRAY);
    }


    if (state->game_over) {
        DrawText("GAME OVER!", 300, 150, 30, RED);
        DrawText("*Press 'R' to Replay*",300,500,20,WHITE);
    }
    EndDrawing();
}


int main(void) {
    
    srand((unsigned int)time(NULL));
	InitAudioDevice();
	sou = LoadSound("eat.wav");
    GameState state = { 0 };
    state.best = LoadBest();
    InitWindow(800, 600, "snakegame");
    state.length = 3;
    state.dir = DIR_RIGHT;
    state.next_dir = DIR_RIGHT;
    state.SnakeHead[0] = (Vector2){ 380,280 };
    state.SnakeHead[1] = (Vector2){ 360,280 };
    state.SnakeHead[2] = (Vector2){ 340,280 };
	state.sco = 5;  
    state.dif = NORMAL;
    state.score = 0;
    state.moveTimer = 0.0f;
    state.moveInerval = 0.2f;
    state.game_over = false;
    SpawnFood(&state);
    SetTargetFPS(60);

     miu = LoadMusicStream("snakemusic.wav");


    PlayMusicStream(miu);
    while (!WindowShouldClose()) {
        SetMusicVolume(miu, 0.5);
        SetSoundVolume(sou, 0.9);

        update(&state);
        draw(&state);
		UpdateMusicStream(miu);


    }
    
    CloseWindow();
	CloseAudioDevice();
    return 0;
}