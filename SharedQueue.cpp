// Shared queue implementation using mutex for synchronization, and a circular buffer to manage the queue. The producer and consumer access methods are designed to be thread-safe, allowing multiple producers and consumers to interact with the queue without

#include <string>
#include <mutex>

class SharedQueue
{

private:
    int size;
    std::string *queue;
    int consumerIndex;
    int producerIndex;
    std::mutex mtx;

public:
    SharedQueue(int size)
    {
        this->size = size;
        queue = new std::string[size];
        consumerIndex = 0;
        producerIndex = 0;
    }

    std::string consumerAccess()
    {
        std::lock_guard<std::mutex> lock(mtx);

        if (consumerIndex == producerIndex)
            return "";

        int temp = consumerIndex;
        consumerIndex = (consumerIndex + 1) % size;

        return queue[temp];
    }

    bool producerAccess(std::string s)
    {
        std::lock_guard<std::mutex> lock(mtx);

        if ((producerIndex + 1) % size == consumerIndex)
            return false;

        int temp = producerIndex;
        producerIndex = (producerIndex + 1) % size;

        queue[temp] = s;
        return true;
    }

    ~SharedQueue()
    {
        delete[] queue;
    }
};
