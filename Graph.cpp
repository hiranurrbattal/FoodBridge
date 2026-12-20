#include "Graph.h"
#include <iostream>
#include "Queue.h"
#include <limits>

int Graph::addCenter(const std::string& name)
{
    centers.push_back(name);
    adjacencyList.push_back({});
    return static_cast<int>(centers.size()) - 1;
}

void Graph::addRoad(int from, int to, int distance)
{
    int count = static_cast<int>(centers.size());

    if (from < 0 || from >= count ||
        to < 0 || to >= count ||
        distance < 0)
    {
        std::cout << "Gecersiz merkez numarasi veya mesafe!\n";
        return;
    }

    adjacencyList[from].push_back({ to, distance });
    adjacencyList[to].push_back({ from, distance });
}

void Graph::display() const
{
    for (int i = 0; i < static_cast<int>(centers.size()); i++)
    {
        std::cout << centers[i] << " -> ";

        for (const Edge& edge : adjacencyList[i])
        {
            std::cout << centers[edge.destination]
                << " (" << edge.distance << " km)  ";
        }

        std::cout << std::endl;
    }
}

void Graph::bfs(int start) const
{
    int count = static_cast<int>(centers.size());

    if (start < 0 || start >= count)
    {
        std::cout << "Gecersiz baslangic merkezi!\n";
        return;
    }

    std::vector<bool> visited(count, false);
    Queue waiting;

    visited[start] = true;
    waiting.push(start);

    while (!waiting.isEmpty())
    {
        int current;
        waiting.pop(current);

        std::cout << centers[current] << std::endl;

        for (const Edge& edge : adjacencyList[current])
        {
            if (!visited[edge.destination])
            {
                visited[edge.destination] = true;
                waiting.push(edge.destination);
            }
        }
    }
}

void Graph::dijkstra(int start, int destination) const
{
    int count = static_cast<int>(centers.size());

    if (start < 0 || start >= count ||
        destination < 0 || destination >= count)
    {
        std::cout << "Gecersiz merkez numarasi!\n";
        return;
    }

    const int infinity = std::numeric_limits<int>::max();

    std::vector<int> distances(count, infinity);
    std::vector<int> previous(count, -1);
    std::vector<bool> visited(count, false);

    distances[start] = 0;

    for (int i = 0; i < count; i++)
    {
        int current = -1;

        for (int j = 0; j < count; j++)
        {
            if (!visited[j] &&
                (current == -1 || distances[j] < distances[current]))
            {
                current = j;
            }
        }

        if (current == -1 || distances[current] == infinity)
            break;

        visited[current] = true;

        for (const Edge& edge : adjacencyList[current])
        {
            if (distances[current] <= infinity - edge.distance &&
                distances[current] + edge.distance < distances[edge.destination])
            {
                distances[edge.destination] = distances[current] + edge.distance;
                previous[edge.destination] = current;
            }
        }
    }

    if (distances[destination] == infinity)
    {
        std::cout << "Bu merkeze ulasilamiyor.\n";
        return;
    }

    std::vector<int> path;

    for (int current = destination; current != -1; current = previous[current])
        path.push_back(current);

    std::cout << "En kisa yol: ";

    for (int i = static_cast<int>(path.size()) - 1; i >= 0; i--)
    {
        std::cout << centers[path[i]];

        if (i > 0)
            std::cout << " -> ";
    }

    std::cout << "\nToplam mesafe: "
        << distances[destination] << " km\n";
}