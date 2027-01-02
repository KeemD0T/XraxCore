
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include "Server.h"
#include "Socket.h"

using namespace std;

Server::Server(CommandHandler &handler)
    : commandhandler(handler)
{
}

void Server::start()
{
    // A structure that holds the network address information
    SOCKADDR_IN serverAddress{};
    WSADATA wsadata;

    int value;
    int data;

    // Initialize Winsock before creating any sockets
    data = WSAStartup(MAKEWORD(2, 2), &wsadata);

    if (data == 0)
    {
        cout << "Winsock initialization successful" << endl;
    }
    else
    {
        cout << "Winsock initialization failed: " << data << endl;
        return;
    }

    // Standalone scope controls the lifetime of our Socket objects
    {
        // Socket ownership gets handled by our RAII class
        // AF_INET selects IPv4
        // SOCK_STREAM selects stream communication
        // IPPROTO_TCP selects TCP
        Socket serverSocket(
            ::socket(
                AF_INET,
                SOCK_STREAM,
                IPPROTO_TCP
            )
        );

        if (serverSocket.get() == INVALID_SOCKET)
        {
            cout << "Socket creation failed: "
                 << WSAGetLastError() << endl;
        }
        else
        {
            serverAddress.sin_family = AF_INET;

            // 6379 is the default Redis port
            serverAddress.sin_port = htons(6379);

            // Convert a readable IP address into binary form
            value = inet_pton(
                AF_INET,
                "127.0.0.1",
                &serverAddress.sin_addr
            );

            if (value != 1)
            {
                if (value == 0)
                {
                    cout << "String is invalid" << endl;
                }
                else
                {
                    cout << "IP address conversion error: "
                         << WSAGetLastError() << endl;
                }
            }
            else
            {
                // Assign the configured address to the socket
                if (bind(
                        serverSocket.get(),
                        reinterpret_cast<sockaddr *>(&serverAddress),
                        sizeof(serverAddress)
                    ) == SOCKET_ERROR)
                {
                    cout << "Bind failed: "
                         << WSAGetLastError() << endl;
                }
                else
                {
                    cout << "Socket successfully bound!" << endl;

                    // SOMAXCONN specifies the requested backlog
                    // for pending connection requests
                    if (listen(serverSocket.get(), SOMAXCONN) == SOCKET_ERROR)
                    {
                        cout << "Listen failed: "
                             << WSAGetLastError() << endl;
                    }
                    else
                    {
                        cout << "Server is listening for clients!" << endl;

                        // Information about the incoming client
                        SOCKADDR_IN clientAddress{};
                        int clientAddressSize = sizeof(clientAddress);

                        // Accept a client connection and immediately
                        // wrap the returned socket in our RAII class
                        Socket clientSocket(
                            accept(
                                serverSocket.get(),
                                reinterpret_cast<sockaddr *>(&clientAddress),
                                &clientAddressSize
                            )
                        );

                        if (clientSocket.get() != INVALID_SOCKET)
                        {
                            cout << "Client accepted!" << endl;

                            // ClientConnection will eventually take
                            // ownership of clientSocket
                        }
                        else
                        {
                            cout << "Accept failed: "
                                 << WSAGetLastError() << endl;
                        }
                    }
                }
            }
        }
    } // Socket destructors run here

    // Runs after all Socket objects have been destroyed
    WSACleanup();
}
