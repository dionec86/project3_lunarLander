/**
* Author: Dione
* Assignment: Lunar Lander
* Date due: 6/14/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

/*
AI Citation: 
In this project, I used AI (chatGPT) to help me get through some major hurdles.
Here is the link to my chat history. https://chatgpt.com/share/6a2f93a5-d6f0-83ea-91a6-5b79dd56746c
I mainly used it for the following:
- figuring out the acceleration logic and formula
- explaining errors
- using and learning the keyword extern
*/

#include "CS3113/Entity.h"

struct GameState
{
    Entity *lander;
    Entity *flame;
    Entity* abyss;
    std::vector<Entity*> platforms;
    std::vector<Entity*> collidables;
    Entity* fuelTank;

    Music bgm;
    Sound jumpSound;
};

// Global Constants


constexpr int   NUMBER_OF_PLATFORMS = 6,
                NUMBER_OF_COLLIDABLES = 3;
constexpr float IMAGE_SCALE             = 40.0f,
                PLATFORM_RANGE          = 350.0f,
                HEIGHT_RANGE            = 250.0f,
                FIXED_TIMESTEP          = 1.0f / 60.0f,
                END_GAME_THRESHOLD      = 800.0f,
                INITIAL_FUEL            = 800.0f;

// Global Variables
AppStatus gAppStatus   = RUNNING;
FuelStatus gFuelStatus = STATIC;
float gFuelTank = INITIAL_FUEL;
float gPreviousTicks   = 0.0f,
      gTimeAccumulator = 0.0f;

GameState gState;
Texture2D gBackgroundTexture;
Texture2D gWinBgTexture;
Texture2D gLoseBgTexture;

// Function Declarations
void initialise();
void processInput();
void update();
void render();
void shutdown();

void renderBackground(const Texture2D *texture)
{
    Rectangle textureArea = {
        0.0f, 0.0f,
        static_cast<float>(texture->width),
        static_cast<float>(texture->height)
    };

    Rectangle destinationArea = {
        ORIGIN.x,
        ORIGIN.y,
        static_cast<float>(SCREEN_WIDTH),
        static_cast<float>(SCREEN_HEIGHT)
    };

    Vector2 originOffset = {
        static_cast<float>(SCREEN_WIDTH) / 2.0f,
        static_cast<float>(SCREEN_HEIGHT) / 2.0f
    };

    DrawTexturePro(
        *texture,
        textureArea, destinationArea, originOffset,
        0.0f, WHITE
    );
}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Project 03: Lunar Lander");
    InitAudioDevice();

    /*
    gState.bgm = LoadMusicStream("assets/game/04 - Silent Forest.wav");
    SetMusicVolume(gState.bgm, 0.33f);
    PlayMusicStream(gState.bgm);
    gState.jumpSound = LoadSound("assets/game/Dirt Jump.wav");
    */


    gBackgroundTexture = LoadTexture("assets/game/cafe.png");
    gWinBgTexture = LoadTexture("assets/game/coffee.png");
    gLoseBgTexture = LoadTexture("assets/game/spill.png");

    /*
        ----------- LANDER (MUG) -----------
    */
   float mugSizeRatio = 233.0f / 207.0f;
    gState.lander = new Entity(
        {ORIGIN.x - SCREEN_WIDTH / 2 + 100.0f, ORIGIN.y - 200.0f}, // position
        {IMAGE_SCALE * mugSizeRatio, IMAGE_SCALE},            // scale
        "assets/game/cup.png",                  // texture file address
        PLAYER                                   // entity type
    );

    gState.lander->setColliderDimensions({
        gState.lander->getScale().x,
        gState.lander->getScale().y
    });
    gState.lander->setAcceleration({0.0f, ACCELERATION_OF_GRAVITY});

    /*
        ----------- FLAME -----------
    */

//     std::map<Direction, std::vector<int>> flameAtlas = { 
//         {UP, {0, 1, 2, 3, 4, 5, 6, 7}},
//         {DOWN, {0, 1, 2, 3, 4, 5, 6, 7}}
//     };


//     gState.collidables.push_back(new Entity(
//             {ORIGIN.x - PLATFORM_RANGE + i * (2 * PLATFORM_RANGE / (NUMBER_OF_PLATFORMS - 1)), 
//                                             ORIGIN.y + 250.0f - 50.0f * GetRandomValue(0,6)},         // position
//             {30.0f, 30.0f}, // scale
//             "assets/game/flySheet.png",                                                                 // texture file address
//             ATLAS,
//             { 1, 3 },
//             flyAtlas,
//             NPC                                                                                  // entity type
//         ));

//    float mugSizeRatio = 233.0f / 207.0f;
//     gState.flame = new Entity(
//         {gState.lander->get}, // position
//         {IMAGE_SCALE * mugSizeRatio, IMAGE_SCALE},            // scale
//         "assets/game/flame.png",                  // texture file address
//         FLAME,
//         { 1, 8 },
//         flameAtlas,
//         FLAME                                   // entity type
//     );

    gState.lander->setColliderDimensions({
        gState.lander->getScale().x,
        gState.lander->getScale().y
    });
    gState.lander->setAcceleration({0.0f, ACCELERATION_OF_GRAVITY});

    /*
        ----------- ABYSS (COUNTERTOP) -----------
    */

    gState.abyss = new Entity(
        {ORIGIN.x, ORIGIN.y + 280}, // position
        {1250, 50},            // scale
        "assets/game/countertop.png",                  // texture file address
        ABYSS                                   // entity type
    );

    /*
        ----------- PLATFORMS (SAUCERS) -----------
    */

    float saucerSizeRatio = 32.0f/216.0f;
    for (int i = 0; i < NUMBER_OF_PLATFORMS; i++)
    {
        gState.platforms.push_back(new Entity(
            {ORIGIN.x - PLATFORM_RANGE + i * (2 * PLATFORM_RANGE / (NUMBER_OF_PLATFORMS - 1)), 
                                            ORIGIN.y + 250.0f - 50.0f * GetRandomValue(0,6)},         // position
            {IMAGE_SCALE * mugSizeRatio * 1.7f, 1.5f * IMAGE_SCALE * mugSizeRatio * saucerSizeRatio}, // scale
            "assets/game/saucer.png",                                                                 // texture file address
            PLATFORM                                                                                  // entity type
        ));
    }

    /*
        ----------- COLLIDABLES (FLIES) -----------
    */

    std::map<Direction, std::vector<int>> flyAtlas = { 
        {UP, {0, 1, 2}},
        {DOWN, {0, 1, 2}}
    };

    for (int i = 0; i < NUMBER_OF_COLLIDABLES; i++)
    {
        gState.collidables.push_back(new Entity(
            {ORIGIN.x - PLATFORM_RANGE + i * (2 * PLATFORM_RANGE / (NUMBER_OF_PLATFORMS - 1)), 
                                            ORIGIN.y + 250.0f - 50.0f * GetRandomValue(0,6)},         // position
            {30.0f, 30.0f}, // scale
            "assets/game/flySheet.png",                                                                 // texture file address
            ATLAS,
            { 1, 3 },
            flyAtlas,
            NPC                                                                                  // entity type
        ));


        gState.collidables[i]->setColliderDimensions({15.0f, 15.0f});
        gState.collidables[i]->setSpeed(GetRandomValue(10, 30));
        if (GetRandomValue(0, 1) == 0) gState.collidables[i]->moveUp();
        else  gState.collidables[i]->moveDown();
    }

    /*
        ----------- FUEL -----------
    */
    gState.fuelTank = new Entity(
        {ORIGIN.x, ORIGIN.y - 270.0f}, // position
        {1500.0f, 30.0f},            // scale
        "assets/game/coffeeBeans.png",                  // texture file address
        NONE                                   // entity type
    );


    SetTargetFPS(FPS);
}

void processInput()
{
    gState.lander->resetMovement();

    // gState.ghost->resetMovement();

    if (IsKeyDown(KEY_A)) gState.lander->rotateLeft(); 
    if (IsKeyDown(KEY_D)) gState.lander->rotateRight(); 

    gFuelStatus = STATIC;
    if (IsKeyDown(KEY_SPACE) || IsKeyDown(KEY_W)) {
        if (gFuelTank > 0) {
            gFuelTank -= Entity::THRUST;
            gState.lander->accelerate();
            gFuelStatus = ACCELERATING;
        } else {
            gFuelStatus = DEPLETED;
        }
        // LOG(gFuelTank);
    }

    // if (IsKeyPressed(KEY_W) && gState.xochitl->isCollidingBottom())
    // {
    //     gState.xochitl->jump();
    //     PlaySound(gState.jumpSound);
    // }

    if (GetLength(gState.lander->getMovement()) > 1.0f)
        gState.lander->normaliseMovement();

    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;
}

void update()
{
    float ticks    = (float) GetTime();
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks  = ticks;

    deltaTime += gTimeAccumulator;

    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        UpdateMusicStream(gState.bgm);

        gState.lander->update(FIXED_TIMESTEP, nullptr, gState.abyss, gState.platforms, 
            gState.collidables, gFuelStatus); // TODO: swap out 2nd platforms for colliders
        
        for (size_t i = 0; i < gState.collidables.size(); i++) {
            gState.collidables[i]->update(FIXED_TIMESTEP);
        }

        deltaTime -= FIXED_TIMESTEP;
    }

    // Update fuel tank bar size
    gState.fuelTank->setScale({300.0f * gFuelTank / INITIAL_FUEL, gState.fuelTank->getScale().y});
}

void render()
{
    BeginDrawing();
    ClearBackground(ColorFromHex(BG_COLOUR));

    switch (gGameStatus) {
        case STARTED:
            renderBackground(&gBackgroundTexture);
            gState.lander->render();
            gState.abyss->render();
            for (size_t i = 0; i < gState.platforms.size(); i++) gState.platforms[i]->render();
            for (size_t i = 0; i < gState.collidables.size(); i++) gState.collidables[i]->render();
            // gState.ghost->render();
            gState.fuelTank->render();
            break;
        case WON:
            renderBackground(&gWinBgTexture);
            break;
        case LOST:
            LOG("MISSION FAILED...");
            renderBackground(&gLoseBgTexture);
            break;
        default:
            LOG("MISSION ACCOMPLISHED!");
            ClearBackground(ORANGE);
            break;
    }
    

    EndDrawing();
}

void shutdown()
{
    delete   gState.lander;
    delete gState.abyss;
    for (Entity* platformP : gState.platforms) delete platformP;
    for (Entity* collidableP : gState.collidables) delete collidableP;
    delete gState.fuelTank;
    // delete   gState.ghost;

    UnloadMusicStream(gState.bgm);
    UnloadSound(gState.jumpSound);

    CloseAudioDevice();
    CloseWindow();
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();
        render();
    }

    shutdown();

    return 0;
}
