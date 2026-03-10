#include "utilities.hpp"
#include <fstream>
#include <sstream>
#include <iostream>

Producer **readConfigFile(const char *filename, int &producerCount)
{
    std::ifstream file(filename);
    if (!file)
    {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    std::string line;
    producerCount = 0;
    while (std::getline(file, line))
    {
        if (line.find("PRODUCER") != std::string::npos)
        {
            producerCount++;
        }
    }

    Producer **producers = new Producer *[producerCount];

    file.clear();
    file.seekg(0, std::ios::beg);

    int index = 0;
    std::string configString;
    while (std::getline(file, line))
    {
        if (line.find("PRODUCER") != std::string::npos)
        {
            configString = line + "\n";
            std::getline(file, line);
            configString += line + "\n";
            std::getline(file, line);
            configString += line + "\n";
            producers[index++] = createProducerFromString(configString);
        }
    }

    return producers;
}
