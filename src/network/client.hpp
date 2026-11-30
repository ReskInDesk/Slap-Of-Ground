#pragma once
#include <enet/enet.h>

class Client
{
public:
    Client();
    ~Client();
    void Start();
    void Connect();
    void Update();
    void Stop();
private:
    ENetHost* client = nullptr;
    ENetPeer* serverPeer = nullptr; 
    bool enetInitialized = false;
};