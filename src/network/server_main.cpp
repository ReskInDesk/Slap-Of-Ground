#include "server.hpp"
#include <thread>
#include <chrono>

int main()
{
    Server server;
    server.Start();

    while (true)
    {
        server.Update();
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }

    server.Stop();
    return 0;
}