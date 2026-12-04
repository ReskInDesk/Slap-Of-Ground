#include "client.hpp"
#include "raylib.h"
#include "packets.hpp"
#include <cstring>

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
                    
                }
                break;

                case ENET_EVENT_TYPE_RECEIVE:
                {
                    TraceLog(LOG_INFO, "Received a packet");

                    if (event.packet->dataLength >= sizeof(PacketHeader))
                    {
                        PacketHeader header;
                        memcpy(&header, event.packet->data, sizeof(PacketHeader));

                        if (header.type == PLAYER_ID && event.packet->dataLength == sizeof(PlayerIdPacket))
                        {
                            PlayerIdPacket incomingPacket;

                            memcpy(&incomingPacket, event.packet->data, sizeof(PlayerIdPacket));
                            playerId = incomingPacket.playerId;
                            TraceLog(LOG_INFO, "Your Player Id is: %d", playerId);
                        }
                        else if (header.type == PLAYER_POSITION && event.packet->dataLength == sizeof(PositionPacket))
                        {
                            PositionPacket incomingPacket;
                            memcpy(&incomingPacket, event.packet->data, sizeof(PositionPacket));

                            remotePlayers[incomingPacket.playerId] = incomingPacket.position;

                            TraceLog(LOG_INFO, "player %d position : %.2f, %.2f, %.2f", incomingPacket.playerId, incomingPacket.position.x, incomingPacket.position.y, incomingPacket.position.z);
                        }
                    }
                    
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

void Client::SendPosition(Vector3 position)
{
    if (serverPeer == nullptr || playerId == 0)
    return;

    PositionPacket outgoingPacket;
    outgoingPacket.type = PLAYER_POSITION;
    outgoingPacket.playerId = playerId;
    outgoingPacket.position = position;

    ENetPacket* packet = enet_packet_create(&outgoingPacket, sizeof(outgoingPacket), ENET_PACKET_FLAG_RELIABLE);

    int result = enet_peer_send(serverPeer, 0, packet);

    if (result != 0)
    {
        enet_packet_destroy(packet);
        TraceLog(LOG_WARNING, "Failed to send position");
    }
}

const std::unordered_map<int, Vector3>& Client::GetRemotePlayers() const
{
    return remotePlayers;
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