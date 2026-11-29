#pragma once

enum CollisionLayer
{
    NONE         = 0,
    PLAYER_LAYER = 1 << 0,  // 1
    ENV_LAYER    = 1 << 1,  // 2
    ENEMY_LAYER  = 1 << 2
};
