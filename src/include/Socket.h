// Creating a RAII socket wrapper
// This class owns the raw socket
// RAII = Resoruce Acquistion Is Intilaizaion
// The contrstuctor gets a resoruce and an object will manage it
// The deconstructor releases it automatically
#ifndef SOCKET_H
#define SOCKET_H
// condtiional compliation
//  this checks which operating system you're buliding for
#ifdef _WIN32
#include <winsock2.h>
using NativeSocket = SOCKET;
#else
#include <sys/socket.h>
using NativeSocket = int;
#endif

class Socket
{

private:
    // Every socket object gets its own socket mebmebr
    // this is the raw socket that was mentioned above the header
    NativeSocket socket;

public:
    // Provides access to the native socket handle without transferring ownership.
    NativeSocket get() const noexcept;

    Socket(NativeSocket newSocket);
    // deconstructor that runs when the socket object is destroyed
    ~Socket();

    // allow ownership to transfer beetween objects
    // && creates a R value reference
    // this allows us to transfer ownership of resources instead of copying them
    // nonexcept - the operation won't throw an exeception
    Socket(Socket &&other) noexcept;

    // used when trasnfering owernship into a socket object that
    // already exist
    //
    Socket &operator=(Socket &&other) noexcept;

    // copy prevention
    // we don't want two objects thinking they own the same socket
    // assingn from another object without modifiying the source
    Socket(const Socket &other) = delete;

    // trasfers ownershup into existing object
    Socket &operator=(const Socket &other) = delete;
};

#endif // SOCKET_H