#include <stdio.h>

#define WIDTH 30
#define HEIGHT 15
int ballX, ballY;
int dirX = 1, dirY = -1;
int paddleX;
int score = 0;
int bricks[3][10];
int gameOver = 0;

/* Function to initialize game values */
void setup() {
    int i, j;

    ballX = WIDTH / 2;
    ballY = HEIGHT - 3;
    paddleX = WIDTH / 2 - 2;

    for (i = 0; i < 3; i++)
        for (j = 0; j < 10; j++)
            bricks[i][j] = 1;
}

/* Function to draw game screen */
void draw() {
    int i, j;

    printf("\n");

    /* Top wall */
    for (i = 0; i < WIDTH + 2; i++)
        printf("#");
    printf("\n");

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {

            if (j == 0)
                printf("#");

            if (i == ballY && j == ballX)
                printf("O"); /* Ball */
            else if (i == HEIGHT - 1 &&
                     j >= paddleX &&
                     j <= paddleX + 4)
                printf("="); /* Paddle */
            else if (i < 3 && bricks[i][j / 3])
                printf("X"); /* Bricks */
            else
                printf(" ");

            if (j == WIDTH - 1)
                printf("#");
        }
        printf("\n");
    }

    /* Bottom wall */
    for (i = 0; i < WIDTH + 2; i++)
        printf("#");

    printf("\nScore: %d\n", score);
    printf("Controls: A = Left | D = Right | Q = Quit\n");
}

/* Function to take user input */
void input() {
    char ch;
    printf("Move: ");
    scanf(" %c", &ch);

    if ((ch == 'a' || ch == 'A') && paddleX > 1)
        paddleX--;
    else if ((ch == 'd' || ch == 'D') && paddleX < WIDTH - 6)
        paddleX++;
    else if (ch == 'q' || ch == 'Q')
        gameOver = 1;
}

/* Function to apply game logic */
void logic() {
    ballX += dirX;
    ballY += dirY;

    /* Wall collision */
    if (ballX <= 0 || ballX >= WIDTH - 1)
        dirX = -dirX;

    if (ballY <= 0)
        dirY = -dirY;

    /* Paddle collision */
    if (ballY == HEIGHT - 2 &&
        ballX >= paddleX &&
        ballX <= paddleX + 4)
        dirY = -dirY;

    /* Brick collision */
    if (ballY < 3 && bricks[ballY][ballX / 3]) {
        bricks[ballY][ballX / 3] = 0;
        dirY = -dirY;
        score += 10;
    }

    /* Game Over */
    if (ballY >= HEIGHT - 1)
        gameOver = 1;
}

int main() {
    setup();

    while (!gameOver) {
        draw();
        input();
        logic();
    }

    printf("\nGAME OVER\n");
    printf("Final Score: %d\n", score);
    return 0;
}
