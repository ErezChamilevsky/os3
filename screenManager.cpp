#include "screenManager.hpp"
#include <iostream>

ScreenManager::ScreenManager(std::queue<std::string> &inputBuffer, int initialDoneNum)
    : buffer(inputBuffer), doneNum(initialDoneNum) {}

void ScreenManager::run()
{
    while (doneNum < REQUIRED_DONE_COUNT || !buffer.empty())
    {
        if (!buffer.empty())
        {
            std::string message = buffer.front();
            buffer.pop();

            if (message == "DONE")
            {
                doneNum++;
            }
            else
            {
                std::cout << message << std::endl;
            }
        }
    }

    std::cout << "DONE" << std::endl;
}