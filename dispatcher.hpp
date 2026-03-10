#include <string>
#include <queue>
#include <pthread.h>
#include <mutex>
#include <vector>

class Dispatcher
{
private:
    Producer **producers; // Corrected type
    std::queue<std::string> sportsQueue;
    std::queue<std::string> newsQueue;
    std::queue<std::string> weatherQueue;
    std::mutex dispatcherMutex; // Correctly defined
    int doneCount;
    int numProducers;

public:
    Dispatcher(Producer **producers, int numProducers);
    void roundRobin();
    void sendDone();
    std::queue<std::string> &getWeatherQueue();
    std::queue<std::string> &getNewsQueue();
    std::queue<std::string> &getSportsQueue();
};