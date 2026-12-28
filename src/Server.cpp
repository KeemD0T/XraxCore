
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include "Server.h"

using namespace std;

Server::Server(CommandHandler& handler)
    : commandhandler(handler)
{
}

void Server::start()
{
    // a structure that holds the network address information
    SOCKADDR_IN serverAddress{};
    WSADATA wsadata;

    int value;
    int data;

    // a type specifically for storing socket handles
    SOCKET serversocket = INVALID_SOCKET;
    SOCKET clientSocket = INVALID_SOCKET;

    // keeps track of whether Winsock was successfully initialized
    bool winsockInitialized = false;

    // centralized cleanup routine
    // prevents us from repeating cleanup code throughout the function
    auto cleanup = [&]()
    {
        // releases the individual client socket if it exists
        if (clientSocket != INVALID_SOCKET)
        {
            closesocket(clientSocket);
            clientSocket = INVALID_SOCKET;
        }

        // releases the individual server socket if it exists
        if (serversocket != INVALID_SOCKET)
        {
            closesocket(serversocket);
            serversocket = INVALID_SOCKET;
        }

        // release Winsock resources only if initialization succeeded
        if (winsockInitialized)
        {
            WSACleanup();
            winsockInitialized = false;
        }
    };

    // make word is a Windows helper macro
    // it tells us which version
    // of the networking library we want to use
    data = WSAStartup(MAKEWORD(2, 2), &wsadata);

    // WSAStartup() uses 0 to indicate success
    // some other functions, such as socket(), return
    // INVALID_SOCKET when they fail
    // we can't assume every Windows networking
    // function uses the same success/failure convention

    if (data == 0)
    {
        cout << "Winsock initialization successful" << endl;
        winsockInitialized = true;
    }
    else
    {
        cout << "Winsock initialization failed: " << data << endl;
        return;
    }

    // AF_INET selects IPv4
    // SOCK_STREAM selects stream communication
    // IPPROTO_TCP selects TCP
    // serversocket receives the socket handle returned by Windows

    serversocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (serversocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed: " << WSAGetLastError() << endl;
        cleanup();
        return;
    }

    serverAddress.sin_family = AF_INET;

    // 6379 is the default Redis port
    serverAddress.sin_port = htons(6379);

    // converts a readable IP address into a binary
    // IP address, readable IP address, where to store IP address
    value = inet_pton(AF_INET, "127.0.0.1", &serverAddress.sin_addr);

    if (value == 1)
    {
        cout << "IP address successfully converted" << endl;
    }
    else if (value == 0)
    {
        cout << "String is invalid" << endl;
        cleanup();
        return;
    }
    else if (value == -1)
    {
        cout << "IP address conversion error: "
             << WSAGetLastError() << endl;
        cleanup();
        return;
    }

    // type = sockaddr_in, name = serverAddress
    // reinterpret_cast treats this existing value as a different type
    // bind accepts a general socket address but this uses a
    // more specific IPv4 address structure
    // assigns the configured address to the socket

    if (bind(serversocket,
             reinterpret_cast<sockaddr *>(&serverAddress),
             sizeof(serverAddress)) == SOCKET_ERROR)
    {
        cout << "Bind failed: " << WSAGetLastError() << endl;
        cleanup();
        return;
    }

    cout << "Socket successfully bound!" << endl;

    // SOMAXCONN specifies the requested
    // backlog for pending connection requests waiting to be accepted.
    if (listen(serversocket, SOMAXCONN) == SOCKET_ERROR)
    {
        cout << "Listen failed: " << WSAGetLastError() << endl;
        cleanup();
        return;
    }

    cout << "Server is listening for clients!" << endl;

    // making a new socket for the incoming user
    SOCKADDR_IN clientAddress{};
    int clientAddressSize = sizeof(clientAddress);

    // accept waits for a client connection
    // and returns a new socket dedicated to communicating with that client
    clientSocket = accept(
        serversocket,
        reinterpret_cast<sockaddr *>(&clientAddress),
        &clientAddressSize);

    // getting the client's connection information
    // reinterpret_cast converts the pointer type
    if (clientSocket != INVALID_SOCKET)
    {
        cout << "Client accepted!" << endl;
    }
    else
    {
        cout << "Accept failed: " << WSAGetLastError() << endl;
        cleanup();
        return;
    }

    // temporary cleanup
    // ClientConnection will eventually take ownership
    // of clientSocket and manage its lifecycle
    cleanup();
}
