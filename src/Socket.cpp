
#include "Socket.h"

#ifndef _WIN32
#include <unistd.h>
#endif
Socket::Socket(NativeSocket newSocket)
    : socket(newSocket)
{
}
NativeSocket Socket::get() const noexcept
{
    return socket;
}

// transfers ownership and invalidate the source socket
Socket::Socket(Socket &&other) noexcept
    : socket(other.socket)
{
#ifdef _WIN32
    other.socket = INVALID_SOCKET;
#else
    other.socket = -1;
#endif
}
Socket &Socket::operator=(Socket &&other) noexcept
{
    // check for self assignment

    if (this != &other)
    {

// close the destinations existing socket before taking
#ifdef _WIN32

        if (socket != INVALID_SOCKET)
        {
            closesocket(socket);
        }

#else
        if (socket != -1)
        {
            // Linux code goes here.
            close(socket);
        }
#endif

        // transfer ownership of the source socket to the destination
        socket = other.socket;

        // invalidate the source socket
#ifdef _WIN32
        other.socket = INVALID_SOCKET;
#else
        other.socket = -1;
#endif
    }

    // returns actually destination object because pf "*"
    return *this;
}

// deconstructor checks if socket is valid
//  if the socket is valid it closes
//  does this for linux and windows
Socket::~Socket()
{

#ifdef _WIN32

    if (socket != INVALID_SOCKET)
    {
        closesocket(socket);
    }

#else
    if (socket != -1)
    {
        // Linux code goes here.
        close(socket);
    }
#endif
}