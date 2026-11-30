#include "raylib.h"
#include "network/server.hpp"
#include "network/client.hpp"
#include <string>

int main(int argc, char* argv[])
{
    Server server;
    if (argc > 1)
    {
        if (std::string(argv[1]) == "server")
        {
            server.Start();
            while (true)
            {
                server.Update();
            }
            
        }
        else if (std::string(argv[1]) == "client")
        {
            Client client;
            client.Start();
            client.Connect();

            while (true)
            {
               client.Update();
            }
        }
    }
}