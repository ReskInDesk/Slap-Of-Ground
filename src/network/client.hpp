#pragma once
#include <enet/enet.h>
#include <unordered_map> 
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
    const std::unordered_map<int, Vector3>& GetRemotePlayers() const; 
    void Stop();
private:
    ENetHost* client = nullptr;
    ENetPeer* serverPeer = nullptr; 
    bool enetInitialized = false;
    int playerId = 0;
    std::unordered_map<int, Vector3> remotePlayers;
};