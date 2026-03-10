#include "utilities.hpp"
#include "dispatcher.hpp"
#include "coEditor.hpp"
#include "screenManager.hpp"

#include <pthread.h>
#include <iostream>
#include <cstdlib>
#include <vector>
#include <thread>

void creatingProducerThread(Producer **producers, int producerCount, std::vector<std::thread> &threads)
{
    for (int i = 0; i < producerCount; i++)
    {
        threads.emplace_back(produce, producers[i]);
    }
}


int main()
{

    // int producerCount;
    // Producer **producers = readConfigFile("config.txt", producerCount);
    // Producer **a = producers;
    // //test for readConfigFile
    // // printf("%d\n", producerCount);
    // // for (size_t i = 0; i < producerCount; i++)
    // // {
    // //     printf("%d\n",producers[i]->producerId);
    // // }

    // // test of the creating threads
    // creatingProducerThread(producers, producerCount);

    // //test for adding depatcher without creating thread of it
    // Dispatcher dispatcher(a, producerCount);       // Correct instantiation

    // std::thread dispatcherThread(&Dispatcher::roundRobin, &dispatcher);
    // dispatcherThread.join();
    // printf("done");


    int producerCount;
    Producer **producers = readConfigFile("config.txt", producerCount);

    std::vector<std::thread> threads;

    // Create Dispatcher
    Dispatcher dispatcher(producers, producerCount);


    // Create and run Producer threads
    creatingProducerThread(producers, producerCount, threads);

    // Create thread for Dispatcher's roundRobin
    threads.emplace_back(&Dispatcher::roundRobin, &dispatcher);

    // Wait for all threads to finish
    for (auto &thread : threads)
    {
        thread.join();
    }

    //part of co editors
    std::queue<std::string> buffer;
    std::mutex buffer_mutex;

    CoEditor sportsEditor(dispatcher.getSportsQueue(), buffer, buffer_mutex);
    CoEditor newsEditor(dispatcher.getNewsQueue(), buffer, buffer_mutex);
    CoEditor weatherEditor(dispatcher.getWeatherQueue(), buffer, buffer_mutex);

    threads.emplace_back(&CoEditor::run, &sportsEditor);
    threads.emplace_back(&CoEditor::run, &weatherEditor);
    threads.emplace_back(&CoEditor::run, &newsEditor);

    //join the coeditor threads
    for (size_t i = producerCount + 1; i < threads.size(); i++)
    {
        threads[i].join();
    }
    
    ScreenManager screen(buffer);

    threads.emplace_back(&ScreenManager::run, &screen);

    threads[threads.size() - 1].join();

    // Clean up
    for (int i = 0; i < producerCount; i++)
    {
        delete producers[i];
    }
    delete[] producers;

    return 0;
}