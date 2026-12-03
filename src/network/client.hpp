#pragma once
#include <enet/enet.h>
#include "raylib.h"

class Client
{
public:
    Client();
    ~Client();
    void Start();
    void Connect();
    void Update();
    void SendPosition(Vector3 position);
    void Stop();
private:
    ENetHost* client = nullptr;
    ENetPeer* serverPeer = nullptr; 
    bool enetInitialized = false;
    int playerId = 0;
};