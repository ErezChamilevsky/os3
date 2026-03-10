#ifndef SCREEN_MANAGER_HPP
#define SCREEN_MANAGER_HPP

#include <queue>
#include <string>

class ScreenManager
{
private:
    std::queue<std::string> &buffer;
    int doneNum = 0;
    static const int REQUIRED_DONE_COUNT = 3;

public:
    ScreenManager(std::queue<std::string> &inputBuffer, int initialDoneNum = 0);
    void run();
};

#endif // SCREEN_MANAGER_HPP