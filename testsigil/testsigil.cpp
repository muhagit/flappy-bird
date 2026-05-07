#define _CRT_SECURE_NO_WARNINGS
#include <math.h>    
#include <stdio.h>   
#include <stdlib.h>  
#include <time.h>    
#include "sl.h"      

int main()
{
    srand((unsigned int)time(NULL));
    slWindow(400, 600, "Flappy Bird Amikom", false);

    // 1. Load Aset Visual
    int birdTextures[5];
    birdTextures[0] = slLoadTexture("b1.png");
    birdTextures[1] = slLoadTexture("b2.png");
    birdTextures[2] = slLoadTexture("b3.png");
    birdTextures[3] = slLoadTexture("b4.png");
    birdTextures[4] = slLoadTexture("b5.png");

    int bgTexture = slLoadTexture("background.png");
    int pipeAboveTex = slLoadTexture("pipaatas.png");
    int pipeBelowTex = slLoadTexture("pipabawah.png");
    int font = slLoadFont("white_rabbit.ttf");

    int jumpSound = slLoadWAV("jump.wav");
    int pointSound = slLoadWAV("poin.wav");
    int dieSound = slLoadWAV("die.wav");

    // 2. Variabel State Game
    bool isGameStarted = false;
    bool isGameOver = false;
    bool spacePressedLastFrame = false;
    int score = 0;
    int bestScore = 0; // REKOR TERTINGGI

    // 3. Variabel Burung (PENYESUAIAN VELOCITY REALISTIK)
    float birdX = 100.0f, birdY = 300.0f;
    float gravity = 0.1f;    // Gravitasi lebih kuat
    float velocity = 0.0f;
    float jumpForce = 3.5f;   // Kekuatan lompatan disesuaikan
    int currentFrame = 0;
    float animTimer = 0;

    // 4. Variabel Pipa
    float pipeX = 450.0f;      // Jangan terlalu jauh (layar cuma 400)
    float pipeGap = 180.0f;
    float pipeUpperY = 300.0f; // Mulai dari tengah agar pipa pertama tidak terlalu sulit
    float pipeSpeed = 2.2f;
    float pipeWidth = 60.0f;
    float pipeHeight = 500.0f;
    bool passedPipe = false;

    while (!slShouldClose() && !slGetKey(SL_KEY_ESCAPE))
    {
        bool isSpaceDown = slGetKey(' ');

        if (!isGameStarted) {
            if (isSpaceDown && !spacePressedLastFrame) {
                isGameStarted = true;
                velocity = jumpForce;
                slSoundPlay(jumpSound);
            }
            birdY = 300 + sin(slGetTime() * 5) * 10;
        }
        else if (!isGameOver)
        {
            if ((isSpaceDown && !spacePressedLastFrame) || slGetMouseButton(SL_MOUSE_BUTTON_LEFT)) {
                velocity = jumpForce;
                slSoundPlay(jumpSound);
            }

            velocity -= gravity;
            birdY += velocity;

            pipeX -= pipeSpeed;
            if (pipeX < -pipeWidth) {
                pipeX = 400.0f;
                pipeUpperY = 200.0f + (rand() % 230);
                passedPipe = false;
            }

            if (!passedPipe && birdX > pipeX) {
                score++;
                passedPipe = true;
                slSoundPlay(pointSound);
                // Update best score jika pecah rekor
                if (score > bestScore) bestScore = score;
            }

            // Deteksi Tabrakan
            bool collision = false;
            if (birdX + 18 > pipeX - pipeWidth / 2 && birdX - 18 < pipeX + pipeWidth / 2) {
                if (birdY + 12 > pipeUpperY || birdY - 12 < pipeUpperY - pipeGap) {
                    collision = true;
                }
            }
            if (birdY < 20 || birdY > 580) collision = true;

            if (collision) {
                isGameOver = true;
                slSoundPlay(dieSound);
            }

            animTimer += 0.1f;
            if (animTimer > 1.0f) {
                currentFrame = (currentFrame + 1) % 5;
                animTimer = 0;
            }
        }
        else {
            if (slGetKey('R')) {
                birdY = 300;
                velocity = 0;
                pipeX = 500;
                score = 0;
                passedPipe = false;
                isGameOver = false;
                isGameStarted = false;
            }
        }

        spacePressedLastFrame = isSpaceDown;

        // --- RENDER ---
        slSetForeColor(1.0, 1.0, 1.0, 1.0);
        slSprite(bgTexture, 200, 300, 400, 600);

        slSprite(pipeAboveTex, pipeX, pipeUpperY + (pipeHeight / 2.0f), pipeWidth, pipeHeight);
        slSprite(pipeBelowTex, pipeX, (pipeUpperY - pipeGap) - (pipeHeight / 2.0f), pipeWidth, pipeHeight);

        slSprite(birdTextures[currentFrame], birdX, birdY, 50, 50);

        // --- UI SKOR TENGAH ---
        slSetFont(font, 45);
        slSetTextAlign(SL_ALIGN_CENTER);
        char scoreText[16];
        sprintf(scoreText, "%d", score);
        slText(200, 530, scoreText);

        // --- UI BEST SCORE (POJOK KIRI ATAS) ---
        slSetFont(font, 18);
        slSetTextAlign(SL_ALIGN_LEFT);
        char bestText[24];
        sprintf(bestText, "Best: %d", bestScore);
        slText(20, 570, bestText);

        // --- UI INSTRUKSI AWAL (LEBIH KECIL) ---
        if (!isGameStarted && !isGameOver) {
            slSetTextAlign(SL_ALIGN_CENTER);
            slSetFont(font, 22); // Font diperkecil agar elegan
            slText(200, 200, "Tekan Spasi untuk Mulai");
        }

        if (isGameOver) {
            slSetTextAlign(SL_ALIGN_CENTER);
            slSetForeColor(1.0, 0.0, 0.0, 1.0);
            slSetFont(font, 40);
            slText(200, 300, "GAME OVER");
            slSetFont(font, 20);
            slSetForeColor(1.0, 1.0, 1.0, 1.0);
            slText(200, 260, "Tekan 'R' untuk Main Lagi");
        }

        slRender();
    }

    slClose();
    return 0;
}