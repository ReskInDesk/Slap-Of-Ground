#include "server.hpp"
#include "raylib.h"

Server::Server()
{
     
}

Server::~Server()
{
    Stop();
}

void Server::Start()
{
    if (enet_initialize() != 0)
    {
        return;
    }

    enetInitialized = true; 

    ENetAddress address = {};
    address.host = ENET_HOST_ANY;
    address.port = 7777;

    server = enet_host_create(
        &address,
        8,
        2,
        0,
        0
    );
  
    if (server != nullptr)
    {
        TraceLog(LOG_INFO, "Server started successfully");
    }

    if (server == nullptr)
    {
        TraceLog(LOG_INFO, "Server failed to Start");
        Stop();
        return;
    }
}

void Server::Update()
{
    if (server != nullptr)
    {
        ENetEvent event;
        while (enet_host_service(server, &event, 0) > 0)
        {
            switch (event.type)
            {
                case ENET_EVENT_TYPE_CONNECT:
                {
                    TraceLog(LOG_INFO, "A client connected");
                }
                break;

                case ENET_EVENT_TYPE_RECEIVE:
                {
                    TraceLog(LOG_INFO, "Received In-Game Event");

                    const char* receiver = reinterpret_cast<const char*>(event.packet->data);
                    
                    TraceLog(LOG_INFO, "Message: %s", receiver);
                  
                    enet_packet_destroy(event.packet);
                }
                break;

                case ENET_EVENT_TYPE_DISCONNECT:
                {
                    TraceLog(LOG_INFO, "A    client disconnected");
                }
                break;
            } 
        }
    }
    else
    {
        return;
    }
}

void Server::Stop()
{
    if (server != nullptr)
    {
        enet_host_destroy(server);
        server = nullptr;
    }

    if (enetInitialized == true)
    {
        enet_deinitialize();
        enetInitialized = false;
    }
}