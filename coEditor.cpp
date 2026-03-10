#include "coEditor.hpp"
#include "utilities.hpp"
#include <thread>
#include <chrono>
#include <iostream>

CoEditor::CoEditor(std::queue<std::string> &in_queue,
                   std::queue<std::string> &out_queue,
                   std::mutex &out_mutex)
    : input_queue(in_queue), output_queue(out_queue), output_mutex(out_mutex) {}

void CoEditor::run()
{
    while (true)
    {
        // If input queue is empty, yield to other threads and continue checking
        if (input_queue.empty())
        {
            std::this_thread::yield();
            continue;
        }

        // Get the next message from the input queue
        std::string message = input_queue.front();
        input_queue.pop();

        // Check if it's a "DONE" message
        if (message == "DONE")
        {
            // Pass "DONE" message without waiting
            {
                std::lock_guard<std::mutex> lock(output_mutex);
                output_queue.push(message);
            }
            break; // Exit the loop and terminate the CoEditor
        }

        // Simulate editing process by sleeping for 0.1 seconds
        std::this_thread::sleep_for(std::chrono::milliseconds(100));

        // Pass the edited message to the shared output queue
        {
            std::lock_guard<std::mutex> lock(output_mutex);
            output_queue.push(message);
        }
    }
}