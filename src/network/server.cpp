#include "server.hpp"
#include "raylib.h"
#include "packets.hpp"
#include <cstring>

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
        TraceLog(LOG_ERROR, "ENet initialization failed");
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

    if (server == nullptr)
    {
        TraceLog(LOG_ERROR, "Server failed to start");
        Stop();
        return;
    }

    TraceLog(LOG_INFO, "Server started successfully");
}

void Server::Update()
{
    if (server == nullptr)
        return;

    ENetEvent event;

    while (enet_host_service(server, &event, 0) > 0)
    {
        switch (event.type)
        {
            case ENET_EVENT_TYPE_CONNECT:
            {
                TraceLog(LOG_INFO, "A client connected");

                nextPlayerId++;
                player[event.peer] = nextPlayerId;

                PlayerIdPacket outgoingIdPacket;
                outgoingIdPacket.type = PLAYER_ID;
                outgoingIdPacket.playerId = nextPlayerId;

                ENetPacket* idPacket = enet_packet_create(
                    &outgoingIdPacket,
                    sizeof(outgoingIdPacket),
                    ENET_PACKET_FLAG_RELIABLE
                );

                if (enet_peer_send(event.peer, 0, idPacket) != 0)
                {
                    enet_packet_destroy(idPacket);
                    TraceLog(LOG_ERROR, "Failed to send player ID");
                }

                TraceLog(LOG_INFO, "Player ID: %d", nextPlayerId);
            }
            break;

            case ENET_EVENT_TYPE_RECEIVE:
            {
                TraceLog(LOG_INFO, "Received in-game packet");

                if (event.packet->dataLength >= sizeof(PacketHeader))
                {
                    PacketHeader header;

                    memcpy(
                        &header,
                        event.packet->data,
                        sizeof(PacketHeader)
                    );

                    if (
                        header.type == PLAYER_POSITION &&
                        event.packet->dataLength == sizeof(PositionPacket)
                    ) 
                    {
                        PositionPacket incomingPacket;

                        memcpy(
                            &incomingPacket,
                            event.packet->data,
                            sizeof(PositionPacket)
                        );

                        auto sender = player.find(event.peer);

                        if (sender != player.end())
                        {
                            int senderId = sender->second;

                            PositionPacket outgoingPacket;
                            outgoingPacket.type = PLAYER_POSITION;
                            outgoingPacket.playerId = senderId;
                            outgoingPacket.position = incomingPacket.position;

                            for (const auto& entry : player)
                            {
                                ENetPeer* targetPeer = entry.first;

                                if (targetPeer == event.peer)
                                    continue;

                                ENetPacket* positionPacket = enet_packet_create(
                                    &outgoingPacket,
                                    sizeof(outgoingPacket),
                                    ENET_PACKET_FLAG_RELIABLE
                                );

                                if (enet_peer_send(targetPeer, 0, positionPacket) != 0)
                                {
                                    enet_packet_destroy(positionPacket);
                                    TraceLog(LOG_WARNING, "Position packet send failed");
                                }
                            }
                        }
                    }
                }

                enet_packet_destroy(event.packet);
            }
            break;

            case ENET_EVENT_TYPE_DISCONNECT:
            {
                TraceLog(LOG_INFO, "A client disconnected");

                player.erase(event.peer);
            }
            break;
        }
    }
}

void Server::Stop()
{
    if (server != nullptr)
    {
        enet_host_destroy(server);
        server = nullptr;
    }

    if (enetInitialized)
    {
        enet_deinitialize();
        enetInitialized = false;
    }
}
