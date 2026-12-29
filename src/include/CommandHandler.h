
#ifndef COMMANDHANDLER_H
#define COMMANDHANDLER_H

#include "database.h"
#include <string>

class CommandHandler
{
private:
    Database& database;

public:
    CommandHandler(Database& db);

  void executeCommand(string command );

};

#endif
