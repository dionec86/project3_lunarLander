#ifndef CS3113_H
#define CS3113_H
#define LOG(argument) std::cout << argument << '\n'

#include "raylib.h"
#include "rlgl.h"
#include "raymath.h"
#include <math.h>
#include <time.h>
#include <stdio.h>
#include <map>
#include <vector>
#include <string>
#include <iostream>



enum AppStatus   { TERMINATED, RUNNING };
enum GameStatus   { STARTED, WON, LOST};
enum TextureType { SINGLE, ATLAS       };

extern GameStatus gGameStatus;


constexpr int SCREEN_WIDTH  = 1000,
              SCREEN_HEIGHT = 600,
              FPS           = 120;

constexpr char    BG_COLOUR[]      = "#C0897E";
constexpr Vector2 ORIGIN           = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 },
                  FLY_ATLAS_DIMENSIONS = { 1, 3 },
                  FLAME_ATLAS_DIMENSIONS = { 1, 8 };

static constexpr float  ACCELERATION_OF_GRAVITY = 5.0f;

Color ColorFromHex(const char *hex);
void Normalise(Vector2 *vector);
float GetLength(const Vector2 vector);
Rectangle getUVRectangle(const Texture2D *texture, int index, int rows, int cols);

#endif // CS3113_H