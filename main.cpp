#include "include/server.h"
#include <ctime>
using namespace std;

int main()
{
    Server server("127.0.0.1", 9011);

    server.startTCP();
    server.startUDP();
    server.runEpoll();
    return 0;
}
