#include <classes.hpp>

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

Grain line_string_to_grain(std::stringstream string_stream)
{
    Grain g;
    std::string chunk;

    enum Turn
    {
        ID = 0,
        CX,
        CY,
        AREA_PX,
        LENGTH_MM,
        WIDTH_MM,
        MEAN_R,
        MEAN_G,
        MEAN_B,
        M_CLASS
    };

    int turn = Turn::ID;

    while (std::getline(string_stream, chunk, ','))
    {
        switch (turn)
        {
        case Turn::ID:
            g.id = std::stoi(chunk);
            break;
        case Turn::CX:
            g.cx = std::stod(chunk);
            break;
        case Turn::CY:
            g.cy = std::stod(chunk);
            break;
        case Turn::AREA_PX:
            g.area_px = std::stoi(chunk);
            break;
        case Turn::LENGTH_MM:
            g.length_mm = std::stod(chunk);
            break;
        case Turn::WIDTH_MM:
            g.width_mm = std::stod(chunk);
            break;
        case Turn::MEAN_R:
            g.mean_r = std::stod(chunk);
            break;
        case Turn::MEAN_G:
            g.mean_g = std::stod(chunk);
            break;
        case Turn::MEAN_B:
            g.mean_b = std::stod(chunk);
            break;
        case Turn::M_CLASS:
            g.m_class = chunk;
            break;
        } // any better way than doing like this??

        turn++;
    }

    return g;
}

int main()
{
    std::unordered_map<std::string, std::vector<Grain>> global_map;
    std::ifstream csv_importer("../data/RS-1041_objects.csv");
    std::string line;

    if (!csv_importer.is_open())
    {
        std::cout << "File not present";
        return 0;
    }

    short iteration = 0;
    int longest_length = -100, shortest_length = 99999, avg_length = 0;
    while (std::getline(csv_importer, line))
    {
        // this condn to skip the first line which will be (id,cx,cy...)
        if (iteration == 0)
        {
            iteration++;
            continue;
        }
        Grain g = line_string_to_grain(std::stringstream(line));

        if (g.length_mm > longest_length)
            longest_length = g.length_mm;
        if (g.length_mm < shortest_length)
            shortest_length = g.length_mm;

        avg_length += g.length_mm;

        global_map[g.m_class].push_back(g);
    }

    avg_length /= global_map.size();

    for (auto it : global_map)
    {
        std::cout << "No.of " << it.first << ": " << it.second.size() << '\n';
    }

    float prcnt = static_cast<float>(global_map["broken"].size()) /
                  (global_map["broken"].size() + global_map["whole"].size()) * 100;
    std::cout << "\nBroken (%) = " << prcnt << '\n';

    std::cout << "\nLongest: " << longest_length << "\nShortest: " << shortest_length
              << "\nAverage: " << avg_length;

    return 0;
}
