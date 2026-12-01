#include "client.hpp"
#include "raylib.h"

Client::Client()
{
    
}

void Client::Start()
{
    if (enet_initialize() != 0)
    {
        return;
    }
    enetInitialized = true;
  
    client = enet_host_create(nullptr, 1, 2, 0, 0);
    if (client == nullptr)
    {
        Stop();
        return;
    }
} 

void Client::Connect()
{
    ENetAddress address = {};
    address.port = 7777;
  
    enet_address_set_host(&address, "127.0.0.1");
    serverPeer = enet_host_connect(client, &address, 2, 0);
    if (serverPeer == nullptr)
    {
        TraceLog(LOG_INFO, "couldn't connect to server");
        return;
          
    }
}

void Client::Update()
{
    if (client != nullptr)
    {
        ENetEvent event;
        while (enet_host_service(client, &event, 0) > 0)
        {
            switch  (event.type)
            {
                case ENET_EVENT_TYPE_CONNECT:
                {
                    TraceLog(LOG_INFO, "connected to server");
                  
                    const char* message = "Hello Server";
                    ENetPacket* packet = enet_packet_create(message, strlen(message) + 1, ENET_PACKET_FLAG_RELIABLE);

                    int sender = enet_peer_send(serverPeer, 0, packet);

                    if (sender == 0)
                    {
                        TraceLog(LOG_INFO, "sending successful");
                    }
                    else 
                    {
                        TraceLog(LOG_INFO, "sending failed");
                    }
                  
                }
                break;

                case ENET_EVENT_TYPE_RECEIVE:
                {
                    TraceLog(LOG_INFO, "Received a packet");
                    enet_packet_destroy(event.packet);
                }
                break;  

                case ENET_EVENT_TYPE_DISCONNECT:
                {
                    TraceLog(LOG_INFO, "disconnected to server");
                }
                break;
            }
        }
    }
}

void Client::Stop()
{
    if (serverPeer != nullptr)
    {
        enet_peer_disconnect_now(serverPeer, 0);
        serverPeer = nullptr;
    }

    if (client != nullptr)
    {
        enet_host_destroy(client);
        client = nullptr;
    }

    if (enetInitialized == true)
    {
        enet_deinitialize();
        enetInitialized = false;
    }
}

Client::~Client()
{
    Stop();
}