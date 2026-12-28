#include "CommandHandler.h"
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

class ClientConnection
{

private:
    SOCKET clientsocket;
    CommandHandler &commandhandler;

public:
    // goign to return actions for handling the connections
    void handleConnection();

    // receives the socket handle
    //  receives a refernce to a Coommandhandler object
    ClientConnection(SOCKET socket, CommandHandler &handler)
        : clientsocket(socket), commandhandler(handler)
    {
    }

    //closes its clients socket when communication
    //with the server is over
    ~ClientConnection()
    {
        if (clientsocket != INVALID_SOCKET)
        {
            closesocket(clientsocket);
        }
    }
};