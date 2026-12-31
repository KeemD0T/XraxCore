
#include "Socket.h"

Socket::Socket(NativeSocket newSocket)
    : socket(newSocket)
{
    
}

Socket::~Socket()
    {

        if (socket != -1)
        {

#ifdef _WIN32
            closesocket();
#else
            close();
            #include <unistd.h>
#endif
        }
    }