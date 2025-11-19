#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <iostream>
#include "SDL3/SDL.h"
#include "SDL3/SDL_main.h"

int *gFrameBuffer; // for heap allocation - gFrameBuffer is a contiguous memory block of ints on the heap
SDL_Window *gSDLWindow;
SDL_Renderer *gSDLRenderer;
SDL_Texture *gSDLTexture;
static int gDone;
const int WINDOW_WIDTH = 1920 / 2;
const int WINDOW_HEIGHT = 1080 / 2;

bool update()
{
    SDL_Event e;
    if (SDL_PollEvent(&e))
    {
        if (e.type == SDL_EVENT_QUIT)
        {
            return false;
        }
        if (e.type == SDL_EVENT_KEY_UP && e.key.key == SDLK_ESCAPE)
        {
            return false;
        }
    }

    char *pix;
    int pitch;

    SDL_LockTexture(gSDLTexture, NULL, (void **)&pix, &pitch);

    for (int i = 0, sp = 0, dp = 0; i < WINDOW_HEIGHT; ++i, sp += WINDOW_WIDTH, dp += pitch)
    {
        memcpy(pix + dp, gFrameBuffer + sp, WINDOW_WIDTH * 4);
    }

    SDL_UnlockTexture(gSDLTexture);
    SDL_RenderTexture(gSDLRenderer, gSDLTexture, NULL, NULL);
    SDL_RenderPresent(gSDLRenderer);
    SDL_Delay(2);

    return true;
}

void putpixel(int x, int y, int color)
{
    if (x < 0 ||
        y < 0 ||
        x >= WINDOW_WIDTH ||
        y >= WINDOW_HEIGHT)
    {
        return;
    }
    *(gFrameBuffer + (y * WINDOW_WIDTH + x)) = color;
}

const unsigned char sprite[] =
    {
        0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0,
        0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0,
        0, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 0,
        0, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 0,
        0, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 0,
        1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1,
        0, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 0,
        0, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 0,
        0, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 0,
        0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0,
        0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0};

void drawsprite(int x, int y, unsigned int color)
{
    int i, j, c, yofs;
    yofs = y * WINDOW_WIDTH + x;
    for (i = 0, c = 0; i < 16; i++)
    {
        for (j = 0; j < 16; j++, c++)
        {
            if (sprite[c])
            {
                if (sprite[c] == 1)
                {
                    gFrameBuffer[yofs + j] = color;
                }
                else
                {
                    gFrameBuffer[yofs + j] = color * 2;
                }
            }
        }
        yofs += WINDOW_WIDTH;
    }
}

void init()
{
    for (int i = 0; i < WINDOW_WIDTH * WINDOW_HEIGHT; i++)
        gFrameBuffer[i] = 0xff000000;

    for (int i = 0; i < WINDOW_WIDTH; i++)
    {
        int p = (int)((sin((i + 3247) * 0.02) * 0.3 +
                       sin((i + 2347) * 0.04) * 0.1 +
                       sin((i + 4378) * 0.01) * 0.6) *
                          100 +
                      (WINDOW_HEIGHT * 2 / 3));
        int pos = p * WINDOW_WIDTH + i;
        for (int j = p; j < WINDOW_HEIGHT; j++)
        {
            gFrameBuffer[pos] = 0xff007f00;
            pos += WINDOW_WIDTH;
        }
    }

    for (int i = 0; i < 9; i++)
    {
        int x = i * 100;
        std::cout << "Rand tree start: " << x << std::endl;
        for (int j = WINDOW_HEIGHT - 2; j >= 0; j--)
        {
            if (gFrameBuffer[j * WINDOW_WIDTH + x] == 0xff000000)
            {
                std::cout << "Start of black pixel: " << x << std::endl;
                int yofs = j * WINDOW_WIDTH + x;
                for (int w = 0; w < 20; w++)
                { // width of tree
                    if (gFrameBuffer[yofs + w] == 0xff000000)
                    {
                        gFrameBuffer[yofs + w] = 0xFF13458B;
                        for (int l = 1; l < 60; l++)
                        {
                            gFrameBuffer[yofs + w - (WINDOW_WIDTH * l)] = 0xFF13458B;
                        }

                        int under = 1;
                        while (*(gFrameBuffer + (yofs + w + (WINDOW_WIDTH * under))) == 0xff000000) {
                            *(gFrameBuffer + (yofs + w + (WINDOW_WIDTH * under))) = 0xFF13458B;
                            under++;
                        }
                    }
                    else
                    {
                        for (int ofs = 1; ofs < 50; ofs++)
                        {
                            if (gFrameBuffer[yofs + w - (WINDOW_WIDTH * ofs)] == 0xff000000)
                            {
                                gFrameBuffer[yofs + w] = 0xFF13458B;
                                for (int l = 1; l < 60; l++)
                                {
                                    gFrameBuffer[yofs + w - (WINDOW_WIDTH * l)] = 0xFF13458B;
                                }
                                break;
                            }
                        }
                    }
                }
                break;
            }
        }
    }
}

void newsnow()
{
    for (int i = 0; i < 2; i++)
        gFrameBuffer[rand() % (WINDOW_WIDTH - 2) + 1] = 0xffffffff;
}

void snowfall()
{
    for (int j = WINDOW_HEIGHT - 2; j >= 0; j--)
    {
        int ypos = j * WINDOW_WIDTH;
        for (int i = 1; i < WINDOW_WIDTH - 1; i++)
        {
            if (gFrameBuffer[ypos + i] == 0xffffffff)
            {
                if (gFrameBuffer[ypos + i + WINDOW_WIDTH] == 0xff000000)
                {
                    gFrameBuffer[ypos + i + WINDOW_WIDTH] = 0xffffffff;
                    gFrameBuffer[ypos + i] = 0xff000000;
                }
                else if (gFrameBuffer[ypos + i + WINDOW_WIDTH - 1] == 0xff000000)
                {
                    gFrameBuffer[ypos + i + WINDOW_WIDTH - 1] = 0xffffffff;
                    gFrameBuffer[ypos + i] = 0xff000000;
                }
                else if (gFrameBuffer[ypos + i + WINDOW_WIDTH + 1] == 0xff000000)
                {
                    gFrameBuffer[ypos + i + WINDOW_WIDTH + 1] = 0xffffffff;
                    gFrameBuffer[ypos + i] = 0xff000000;
                }
                else if (gFrameBuffer[ypos + i - WINDOW_WIDTH] == 0xffffffff &&
                         gFrameBuffer[ypos + i - 1 + WINDOW_WIDTH] == 0xffffffff &&
                         gFrameBuffer[ypos + i - 1] == 0xff000000)
                {
                    gFrameBuffer[ypos + i - 1] = 0xffffffff;
                    gFrameBuffer[ypos + i - WINDOW_WIDTH] = 0xff000000;
                }
                else if (gFrameBuffer[ypos + i - WINDOW_WIDTH] == 0xffffffff &&
                         gFrameBuffer[ypos + i + 1 + WINDOW_WIDTH] == 0xffffffff &&
                         gFrameBuffer[ypos + i + 1] == 0xff000000)
                {
                    gFrameBuffer[ypos + i + 1] = 0xffffffff;
                    gFrameBuffer[ypos + i - WINDOW_WIDTH] = 0xff000000;
                }
                
            }
        }
    }
}

void render()
{
    newsnow();
    snowfall();
}

void loop()
{
    if (!update())
    {
        gDone = 1;
    }
    else
    {
        render();
    }
}

int main(int argc, char **argv)
{
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS))
    {
        return -1;
    }

    gFrameBuffer = new int[WINDOW_WIDTH * WINDOW_HEIGHT];
    gSDLWindow = SDL_CreateWindow("SDL3 window", WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    gSDLRenderer = SDL_CreateRenderer(gSDLWindow, NULL);
    gSDLTexture = SDL_CreateTexture(gSDLRenderer, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, WINDOW_WIDTH, WINDOW_HEIGHT);

    if (!gFrameBuffer || !gSDLWindow || !gSDLRenderer || !gSDLTexture)
        return -1;

    init();
    gDone = 0;

    while (!gDone)
    {
        loop();
    }

    SDL_DestroyTexture(gSDLTexture);
    SDL_DestroyRenderer(gSDLRenderer);
    SDL_DestroyWindow(gSDLWindow);
    SDL_Quit();

    return 0;
}
