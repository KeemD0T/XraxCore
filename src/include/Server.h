#include "CommandHandler.h"
using namespace std;

class Server
{

private:
    CommandHandler &commandhandler;

public:
    Server(CommandHandler &);

    void start();
};