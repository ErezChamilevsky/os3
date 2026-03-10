#include "utilities.hpp"
#include "dispatcher.hpp"
#include <mutex>
#include <vector>
#include <queue>
#include <iostream>

Dispatcher::Dispatcher(Producer **producers, int numProducers)
{
    doneCount = 0;
    this->numProducers = numProducers;
    this->producers = new Producer *[numProducers];

    for (int i = 0; i < numProducers; i++)
    {
        this->producers[i] = producers[i]; // Assign the pointers
    }
}

void Dispatcher::roundRobin()
{
    while (this->doneCount != this->numProducers)
    {

        for (size_t i = 0; i < numProducers; i++)
        {
            std::string product = this->producers[i]->popProduct();
            if (product.empty())
            {
                continue;
            }
            else if (product.find("SPORTS") != std::string::npos)
            {
                this->sportsQueue.push(product);
            }
            else if (product.find("WEATHER") != std::string::npos)
            {
                this->weatherQueue.push(product);
            }
            else if (product.find("NEWS") != std::string::npos)
            {
                this->newsQueue.push(product);
            }
            else if (product.find("DONE") != std::string::npos)
            {

                this->doneCount++;
            }
        }
    }
    sendDone();
}

void Dispatcher::sendDone()
{
    this->newsQueue.push("DONE");
    this->weatherQueue.push("DONE");
    this->sportsQueue.push("DONE");
}

std::queue<std::string> &Dispatcher::getSportsQueue()
{
    return this->sportsQueue;
}

std::queue<std::string> &Dispatcher::getNewsQueue()
{
    return this->newsQueue;
}

std::queue<std::string> &Dispatcher::getWeatherQueue()
{
    return this->weatherQueue;
}