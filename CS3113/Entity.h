#ifndef ENTITY_H
#define ENTITY_H

#include "cs3113.h"



enum Direction    { LEFT, UP, RIGHT, DOWN              }; // For walking
enum EntityStatus { ACTIVE, INACTIVE                   };
enum EntityType   { PLAYER, PLATFORM, ABYSS, NPC, FLAME, NONE };
enum AIType       { WANDERER, FOLLOWER, LERPER         };
enum AIState      { WALKING, IDLE, FOLLOWING           };
enum FuelStatus   { STATIC, ACCELERATING, DEPLETED     };

class Entity
{
private:
    Vector2 mPosition;
    Vector2 mMovement;
    Vector2 mVelocity;
    Vector2 mAcceleration;

    Vector2 mScale;
    Vector2 mColliderDimensions;

    Texture2D mTexture;
    TextureType mTextureType;
    Vector2 mSpriteSheetDimensions;

    std::map<Direction, std::vector<int>> mAnimationAtlas;
    std::vector<int> mAnimationIndices;
    Direction mDirection;
    int mFrameSpeed;

    int mCurrentFrameIndex = 0;
    float mAnimationTime = 0.0f;

    bool mIsJumping = false;
    float mJumpingPower = 0.0f;

    int mSpeed;
    float mAngle;

    float mLerpFactor;

    bool mIsCollidingTop    = false;
    bool mIsCollidingBottom = false;
    bool mIsCollidingRight  = false;
    bool mIsCollidingLeft   = false;

    EntityStatus mEntityStatus = ACTIVE;
    EntityType   mEntityType;

    AIType     mAIType;
    AIState    mAIState;
    FuelStatus mFuelStatus;

    // ––– TODO: Add a mLerpFactor field here (float, default value of 2.0f) –––
    //           This controls how quickly the entity approaches its target.

    bool isColliding(const Entity *other) const;
    void checkCollisionY(const std::vector<Entity*>& collidableEntities);
    void checkCollisionX(const std::vector<Entity*>& collidableEntities);
    void resetColliderFlags()
    {
        mIsCollidingTop    = false;
        mIsCollidingBottom = false;
        mIsCollidingRight  = false;
        mIsCollidingLeft   = false;
    }

    void animate(float deltaTime);
    void AIActivate(Entity *target, float deltaTime);
    void AIWander();
    void AIFollow(Entity *target);

    void AILerp(Entity *target, float deltaTime);

    void normaliseAcceleration(float deltaTime);


public:
    static constexpr int   DEFAULT_SIZE          = 250;
    static constexpr int   DEFAULT_SPEED         = 200;
    static constexpr int   DEFAULT_FRAME_SPEED   = 14;
    static constexpr float Y_COLLISION_THRESHOLD = 0.5f;

    

    static constexpr float  ROTATION_ANGLE = 1.0f,
                            THRUST = ACCELERATION_OF_GRAVITY / 10.0f,
                            LAND_ANGLE = 5.0f,
                            LAND_VELOCITY = 20.0f,
                            NPC_Y_RANGE = 200.0f;
    static constexpr Vector2 STANDARD_ACCELERATION = {0, ACCELERATION_OF_GRAVITY};


    Entity();
    Entity(Vector2 position, Vector2 scale, const char *textureFilepath,
        EntityType entityType);
    Entity(Vector2 position, Vector2 scale, const char *textureFilepath,
        TextureType textureType, Vector2 spriteSheetDimensions,
        std::map<Direction, std::vector<int>> animationAtlas,
        EntityType entityType);
    ~Entity();

    // void update(float deltaTime, Entity *player, Entity *collidableEntities,
    //     int collisionCheckCount, Entity* blocks, int blockCount, FuelStatus fuelStatus);
    void update(float deltaTime);
    void update(float deltaTime, Entity *player, Entity* abyss, const std::vector<Entity*>& landingPlatforms, 
        const std::vector<Entity*>& colliders, FuelStatus fuelStatus);
    void render();
    void normaliseMovement() { Normalise(&mMovement); }

    void jump()       { mIsJumping = true;  }
    void activate()   { mEntityStatus  = ACTIVE;   }
    void deactivate() { mEntityStatus  = INACTIVE; }
    void displayCollider();

    bool isActive() const { return mEntityStatus == ACTIVE ? true : false; }

    void moveUp()    { mMovement.y = -1; mDirection = UP;    }
    void moveDown()  { mMovement.y =  1; mDirection = DOWN;  }
    void moveLeft()  { mMovement.x = -1; mDirection = LEFT;  }
    void moveRight() { mMovement.x =  1; mDirection = RIGHT; }

    void rotateLeft() { mAngle += -ROTATION_ANGLE; }
    void rotateRight() { mAngle += ROTATION_ANGLE; }
    void resetAcceleration() { mAcceleration = STANDARD_ACCELERATION; }
    void accelerate() { 

                        mAcceleration.x += THRUST * sin(mAngle * PI / 180);
                         mAcceleration.y -= THRUST * cos(mAngle * PI / 180);
                    }

    // lerp with accelerationY of gravity, accelrationX of 0

    void resetMovement() { mMovement = { 0.0f, 0.0f }; }

    Vector2     getPosition()              const { return mPosition;              }
    Vector2     getMovement()              const { return mMovement;              }
    Vector2     getVelocity()              const { return mVelocity;              }
    Vector2     getAcceleration()          const { return mAcceleration;          }
    Vector2     getScale()                 const { return mScale;                 }
    Vector2     getColliderDimensions()    const { return mColliderDimensions;    }
    Vector2     getSpriteSheetDimensions() const { return mSpriteSheetDimensions; }
    Texture2D   getTexture()               const { return mTexture;               }
    TextureType getTextureType()           const { return mTextureType;           }
    Direction   getDirection()             const { return mDirection;             }
    int         getFrameSpeed()            const { return mFrameSpeed;            }
    float       getJumpingPower()          const { return mJumpingPower;          }
    bool        isJumping()                const { return mIsJumping;             }
    int         getSpeed()                 const { return mSpeed;                 }
    float       getAngle()                 const { return mAngle;                 }
    EntityType  getEntityType()            const { return mEntityType;            }
    AIType      getAIType()                const { return mAIType;                }
    AIState     getAIState()               const { return mAIState;               }
    float       getLerpFactor()            const { return mLerpFactor;            }


    bool isCollidingTop()    const { return mIsCollidingTop;    }
    bool isCollidingBottom() const { return mIsCollidingBottom; }

    std::map<Direction, std::vector<int>> getAnimationAtlas() const { return mAnimationAtlas; }


    void setPosition(Vector2 newPosition)
        { mPosition = newPosition;                 }
    void setMovement(Vector2 newMovement)
        { mMovement = newMovement;                 }
    void setAcceleration(Vector2 newAcceleration)
        { mAcceleration = newAcceleration;         }
    void setScale(Vector2 newScale)
        { mScale = newScale;                       }
    void setTexture(const char *textureFilepath)
        { mTexture = LoadTexture(textureFilepath); }
    void setColliderDimensions(Vector2 newDimensions)
        { mColliderDimensions = newDimensions;     }
    void setSpriteSheetDimensions(Vector2 newDimensions)
        { mSpriteSheetDimensions = newDimensions;  }
    void setSpeed(int newSpeed)
        { mSpeed  = newSpeed;                      }
    void setFrameSpeed(int newSpeed)
        { mFrameSpeed = newSpeed;                  }
    void setJumpingPower(float newJumpingPower)
        { mJumpingPower = newJumpingPower;         }
    void setAngle(float newAngle)
        { mAngle = newAngle;                       }
    void setEntityType(EntityType entityType)
        { mEntityType = entityType;                }
    void setDirection(Direction newDirection)
    {
        mDirection = newDirection;

        if (mTextureType == ATLAS) mAnimationIndices = mAnimationAtlas.at(mDirection);
    }
    void setAIState(AIState newState)
        { mAIState = newState;                     }
    void setAIType(AIType newType)
        { mAIType = newType;                       }

    void setLerpFactor(float lerpFactor) {
        mLerpFactor = lerpFactor;
    }

    // ––– TODO: Add a setLerpFactor setter and a getLerpFactor getter here –––
};

#endif // ENTITY_H
