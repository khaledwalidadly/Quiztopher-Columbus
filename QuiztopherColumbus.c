#include <stdio.h>
#include <raylib.h>
#include <string.h>

#define OPTIONS 4
#define Questions 4

bool saved = false;

typedef struct {
    char question[200];
    char options[OPTIONS][50];
    int correct;
} Question;

int remainingqs(int currentq,int totalnumber) {
    if (currentq >= totalnumber) {
        return 0;
    }
    else { return 1 + remainingqs(currentq + 1, totalnumber); }

}

int main()
{
    int questions = 4,options=4;
    int screenwidth = 1920, screenheight = 900;
    InitWindow(screenwidth, screenheight, "Quiztopher Columbus");
    SetTargetFPS(80);

    Question q[Questions] = {
        {"C is a.....", {"Prog Language","Operating System","browserr","game"},0},
        {"Which is dynamic memory command ?",{"main","printf","scanf","malloc"},3},
        {"Binary Search needs data to be........",{"Random","Sorted","2D","inside string"},1},
        {"In the lab we use a specific compiler.....",{"CodeBlox","VsCode","Visual Studio 2022","online compiler"},2}
    };

    int current_question=0, score = 0;
    Vector2 player = { screenwidth / 2,screenheight / 3 };
    float playerRadius = 25;
    float speed = 6.0f;

    Vector2 answerPos[OPTIONS] = {
        {400,500},
        {800,500},
        {1200,500},
        {1600,500}
    };

    float optionsradius = 30;

    while(!WindowShouldClose()){
        if (IsKeyDown(KEY_RIGHT)) {
            player.x += speed;
        } if (IsKeyDown(KEY_LEFT)) {
            player.x -= speed;
        } if (IsKeyDown(KEY_UP)) {
            player.y -= speed;
        } if (IsKeyDown(KEY_DOWN)) {
            player.y += speed;
        }
        for (int i = 0;i < OPTIONS;i++) {
            if (CheckCollisionCircles(player, playerRadius, answerPos[i], optionsradius)) {
                if (i == q[current_question].correct) {
                    score++;
                }
                current_question++;

                player.x = screenwidth / 2;
                player.y = screenheight / 3;
                break;
            }
        }
        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (current_question < Questions) {
            DrawText("Use the arrows in the keybaord to move to the correct answer", 400, 810, 30, BLACK);
            DrawText(q[current_question].question, 50, 50, 75, RED);
            int qsleft=remainingqs(current_question, Questions);
            DrawText(TextFormat("Questions Remaining: %d", qsleft), 50, 130, 25, BLUE);


            for (int i = 0;i < OPTIONS;i++) {
                DrawCircleV(answerPos[i], optionsradius, GREEN);                
                DrawText(TextFormat("%c", 'A' + i), answerPos[i].x - 10, answerPos[i].y - 50, 25, BLACK);
                DrawText(q[current_question].options[i],answerPos[i].x - 60,answerPos[i].y + 40, 20, DARKGRAY);
            }

            DrawText(TextFormat("Score: %d", score), 1600, 80, 50, BLUE);
            DrawCircleV(player, playerRadius, ORANGE);

        }
        else {
            if (!saved) {
                FILE* file = NULL;
                fopen_s(&file, "scores.txt", "a");
                if (file != NULL) {
                    fprintf_s(file, "Scoreeeee :%d / %d \n", score, Questions);
                    fclose(file);
                }
                saved = true;
            }
            DrawText("You have successfuly fiinished The Exam!", 500, 350, 40, GREEN);
            DrawText(TextFormat("Your Score: %d / %d", score, Questions),450, 420, 30, BLACK);
            DrawText("Press ESC BUTTON ON KEYBAORD to exit", 520, 480, 25, GRAY);
        }


        EndDrawing();


    }
    CloseWindow;
    return 0;
}