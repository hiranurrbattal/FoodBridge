
#include "FileManager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

void saveDonations(Donation arr[], int size)
{
    std::ofstream file("donations.csv");

    if (!file.is_open())
    {
        std::cout << "Dosya kaydedilemedi!\n";
        return;
    }

    file << "ID,DonorName,FoodName,Quantity,ExpirationDate,Location\n";

    for (int i = 0; i < size; i++)
    {
        file << arr[i].id << ","
            << arr[i].donorName << ","
            << arr[i].foodName << ","
            << arr[i].quantity << ","
            << arr[i].expirationDate << ","
            << arr[i].location << "\n";
    }

    file.close();
    std::cout << "Bagislar CSV dosyasina kaydedildi!\n";
}

int loadDonations(Donation arr[], int maxSize)
{
    std::ifstream file("donations.csv");

    if (!file.is_open())
    {
        std::cout << "CSV dosyasi bulunamadi!\n";
        return 0;
    }

    std::string line;
    int count = 0;

    std::getline(file, line);

    while (std::getline(file, line) && count < maxSize)
    {
        std::stringstream ss(line);
        std::string field;

        try
        {
            if (!std::getline(ss, field, ',')) continue;
            arr[count].id = std::stoi(field);

            if (!std::getline(ss, arr[count].donorName, ',')) continue;
            if (!std::getline(ss, arr[count].foodName, ',')) continue;

            if (!std::getline(ss, field, ',')) continue;
            arr[count].quantity = std::stoi(field);

            if (!std::getline(ss, arr[count].expirationDate, ',')) continue;
            if (!std::getline(ss, arr[count].location)) continue;

            count++;
        }
        catch (...)
        {
            std::cout << "Hatali CSV satiri atlandi.\n";
        }
    }

    file.close();
    return count;
}

void saveDonationsJSON(Donation arr[], int size)
{
    std::ofstream file("donations.json");

    if (!file.is_open())
    {
        std::cout << "JSON dosyasi kaydedilemedi!\n";
        return;
    }

    file << "[\n";

    for (int i = 0; i < size; i++)
    {
        file << "  {\n";
        file << "    \"id\": " << arr[i].id << ",\n";
        file << "    \"donorName\": \"" << arr[i].donorName << "\",\n";
        file << "    \"foodName\": \"" << arr[i].foodName << "\",\n";
        file << "    \"quantity\": " << arr[i].quantity << ",\n";
        file << "    \"expirationDate\": \"" << arr[i].expirationDate << "\",\n";
        file << "    \"location\": \"" << arr[i].location << "\"\n";
        file << "  }";

        if (i < size - 1)
            file << ",";

        file << "\n";
    }

    file << "]";

    file.close();
    std::cout << "Bagislar JSON dosyasina kaydedildi!\n";
}

int loadDonationsJSON(Donation arr[], int maxSize)
{
    std::ifstream file("donations.json");

    if (!file.is_open())
    {
        std::cout << "JSON dosyasi bulunamadi!\n";
        return 0;
    }

    std::string line;
    Donation temp{};
    int count = 0;
    bool hasId = false;

    while (std::getline(file, line) && count < maxSize)
    {
        if (line.find("\"id\"") != std::string::npos)
        {
            temp = Donation{};
            temp.id = std::stoi(line.substr(line.find(":") + 1));
            hasId = true;
        }
        else if (line.find("\"donorName\"") != std::string::npos)
        {
            temp.donorName = line.substr(line.find(":") + 2);
            temp.donorName.erase(0, 1);
            temp.donorName.pop_back();
        }
        else if (line.find("\"foodName\"") != std::string::npos)
        {
            temp.foodName = line.substr(line.find(":") + 2);
            temp.foodName.erase(0, 1);

            if (!temp.foodName.empty() && temp.foodName.back() == ',')
                temp.foodName.pop_back();

            if (!temp.foodName.empty() && temp.foodName.back() == '"')
                temp.foodName.pop_back();
        }
        else if (line.find("\"quantity\"") != std::string::npos)
        {
            temp.quantity = std::stoi(line.substr(line.find(":") + 1));
        }
        else if (line.find("\"expirationDate\"") != std::string::npos)
        {
            temp.expirationDate = line.substr(line.find(":") + 2);
            temp.expirationDate.erase(0, 1);
            temp.expirationDate.pop_back();
        }
        else if (line.find("\"location\"") != std::string::npos && hasId)
        {
            temp.location = line.substr(line.find(":") + 2);
            temp.location.erase(0, 1);
            temp.location.pop_back();

            arr[count] = temp;
            count++;
            hasId = false;
        }
    }

    file.close();
    return count;
}
