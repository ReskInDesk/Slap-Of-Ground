#pragma once
#include <unordered_map>
#include <enet/enet.h>

class Server
{
public:
    Server();
    ~Server();

    void Start();
    void Update();
    void Stop();
private:
    ENetHost* server = nullptr;
    bool enetInitialized = false;
    int nextPlayerId = 0;
    std::unordered_map<ENetPeer*, int> player;  
};