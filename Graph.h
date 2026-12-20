#pragma once

#include <string>
#include <vector>

class Graph
{
private:
    
    struct Edge
    {
        int destination;
        int distance;
    };

    
    std::vector<std::string> centers;
    std::vector<std::vector<Edge>> adjacencyList;

public:
    
    int addCenter(const std::string& name);

    
    void addRoad(int from, int to, int distance);

    
    void display() const;
    void bfs(int start) const;
    void dijkstra(int start, int destination) const;
};
