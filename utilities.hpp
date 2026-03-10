#ifndef UTILITIES_HPP
#define UTILITIES_HPP

#include <string>
#include <queue>
#include <pthread.h>


// Producer class definition
class Producer
{
public:
    Producer() : producerId(0), numberOfProductsRemain(0), maxQueueSize(0) {} // Default constructor
    // Constructor
    Producer(int id, int productsRemain, int queueSize);

    // Member functions
    void addProduct(const std::string &product);
    std::string popProduct();

    // Member variables
    int producerId;
    int sportProduced;
    int newsProduced;
    int weatherProduced;
    int numberOfProductsRemain;
    std::queue<std::string> producerQueue;
    int maxQueueSize; // Add maxQueueSize to header
    pthread_mutex_t queueMutex;
    pthread_cond_t notFull; // Condition variable for producers
};

// Non-member function declaration
Producer *createProducerFromString(const std::string &configString);
void *produce(void *arg);
Producer **readConfigFile(const char *filename, int &producerCount);

#endif // UTILITIES_HPP
