#pragma once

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
};