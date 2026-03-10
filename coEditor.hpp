#ifndef COEDITOR_HPP
#define COEDITOR_HPP

#include <queue>
#include <string>
#include <mutex>

class CoEditor
{
private:
    std::queue<std::string> &input_queue;
    std::queue<std::string> &output_queue;
    std::mutex &output_mutex;

public:
    CoEditor(std::queue<std::string> &in_queue,
             std::queue<std::string> &out_queue,
             std::mutex &out_mutex);
    void run();
};

#endif // COEDITOR_HPP