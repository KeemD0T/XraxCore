#include "database.h"
#include "CommandHandler.h"
#include "Server.h"
#include <cctype>
using namespace std;
#include <iostream>

int main()
{
    Database database;
     database.loadFromFile();
    CommandHandler commandhandler(database);
    Server server(commandhandler);
    server.start();
    string command;
   
    
    cout << "Weclome to Xrax!" << endl;

    while (true)
    {

        getline(cin, command);
        string keyword = command.substr(0, command.find(' '));
        for (char &c : keyword)
        {
            c = tolower(c);
        }
        if (keyword != "exit")
        {

            commandhandler.executeCommand(command);
        }
        else
        {
            cout << "Goodbye!" << endl;
            database.saveToFile();

            break;
        }
    }

    return 0;
}
