#include "CommandHandler.h"
#include "Socket.h"
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

class ClientConnection
{

private:
    Socket clientsocket;
    CommandHandler &commandhandler;

public:
    // goign to return actions for handling the connections
    void handleConnection();

    // receives the socket handle
    //  receives a refernce to a Coommandhandler object
    ClientConnection(SOCKET&& socket, CommandHandler &handler)
        : clientsocket (move(socket)), commandhandler(handler)
    {
    }

    //closes its clients socket when communication
    //with the server is over
    
};