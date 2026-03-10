#include "utilities.hpp"
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <unistd.h>
#include <pthread.h>
#include <queue>

std::string types[] = {"SPORTS", "NEWS", "WEATHER"};

// constractor
Producer::Producer(int id, int productsRemain, int queueSize)
    : maxQueueSize(queueSize)
{
    producerId = id;
    sportProduced = 0;
    newsProduced = 0;
    weatherProduced = 0;
    numberOfProductsRemain = productsRemain;
    pthread_mutex_init(&queueMutex, nullptr);
    pthread_cond_init(&notFull, nullptr);
}

void Producer::addProduct(const std::string &product)
{
    // Lock the mutex before checking the queue size
    pthread_mutex_lock(&queueMutex);

    // Wait until there is space in the queue
    while (producerQueue.size() >= maxQueueSize)
    {

        pthread_cond_wait(&notFull, &queueMutex); // Wait for space
    }

    // Add the product to the queue
    producerQueue.push(product);

    // Unlock the mutex
    pthread_mutex_unlock(&queueMutex);
    
}

std::string Producer::popProduct()
{
    pthread_mutex_lock(&queueMutex);

    // Wait until the queue is not empty
    if (producerQueue.empty())
    {
        pthread_cond_signal(&notFull);
        pthread_mutex_unlock(&queueMutex);
        return "";
    }

    
    // Pop the product from the queue
    std::string product = producerQueue.front();
    producerQueue.pop();

    // Signal that the queue is not full
    pthread_cond_signal(&notFull);

    pthread_mutex_unlock(&queueMutex);
    return product;
}



Producer *createProducerFromString(const std::string &configString)
{
    int id, productsRemain, queueSize;
    sscanf(configString.c_str(), "PRODUCER %d\n%d\nqueue size = %d\n", &id, &productsRemain, &queueSize);
    return new Producer(id, productsRemain, queueSize);
}

void *produce(void *arg)
{
    

    Producer *producer = static_cast<Producer *>(arg);
    int productCount = 0;
    srand(time(NULL) + producer->producerId);

    while (productCount < producer->numberOfProductsRemain)
    {
        // random type
        int typeIndex = rand() % 3;
        const std::string &type = types[typeIndex];
        int typeProduced = 0;

        // adding to the history
        if (type == "SPORTS")
        {
            typeProduced = producer->sportProduced++;
        }
        else if (type == "NEWS")
        {
            typeProduced = producer->newsProduced++;
        }
        else if (type == "WEATHER")
        {
            typeProduced = producer->weatherProduced++;
        }

        // creating the string
        std::string product = "producer " + std::to_string(producer->producerId) + " " + type + " " + std::to_string(typeProduced);


        // Use addProduct method
        producer->addProduct(product);

        productCount++;
    }

    // pushing the DONE message
    producer->addProduct("DONE");
    

    return nullptr;
}
