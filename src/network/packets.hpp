#pragma once

#include "raylib.h"

enum PacketType
{
    PLAYER_ID = 1,
    PLAYER_POSITION = 2
};

struct PacketHeader
{
    PacketType type;
};

struct PositionPacket
{
    PacketType type;
    int playerId;
    Vector3 position;
}; 

struct PlayerIdPacket
{
    PacketType type;
    int playerId;
};