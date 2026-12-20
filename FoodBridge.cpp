
#include <iostream>
#include "Donation.h"
#include "AVLTree.h"
#include "Sorting.h"
#include "Search.h"
#include "Stack.h"
#include "FileManager.h"
#include "Graph.h"

int main()
{

    AVLTree tree;

    Donation d1 = { 40, "ABC Firini", "Ekmek", 40, "2026-12-20", "Kadikoy" };
    Donation d2 = { 20, "Market A", "Sut", 15, "2026-12-21", "Besiktas" };
    Donation d3 = { 60, "Market B", "Sebze", 30, "2026-12-22", "Uskudar" };
    Donation d4 = { 10, "ABC Firini", "Meyve", 20, "2026-12-23", "Kadikoy" };
    Donation d5 = { 30, "Market C", "Peynir", 10, "2026-12-24", "Sisli" };

    tree.insert(d1);
    tree.insert(d2);
    tree.insert(d3);
    tree.insert(d4);
    tree.insert(d5);

    Donation donations[5] = {
    {40, "ABC Firini", "Ekmek", 40, "2026-12-20", "Kadikoy"},
    {20, "Market A", "Sut", 15, "2026-12-21", "Besiktas"},
    {60, "Market B", "Sebze", 30, "2026-12-22", "Uskudar"},
    {10, "ABC Firini", "Meyve", 20, "2026-12-23", "Kadikoy"},
    {30, "Market C", "Peynir", 10, "2026-12-24", "Sisli"}
    };

    
    saveDonations(donations, 5);

    
    Donation loadedDonations[10];

    int loadedCount = loadDonations(loadedDonations, 10);

    std::cout << "\nCSV DOSYASINDAN OKUNAN BAGISLAR:\n";

    for (int i = 0; i < loadedCount; i++)
    {
        std::cout << "ID: " << loadedDonations[i].id
            << " | Urun: " << loadedDonations[i].foodName
            << " | Miktar: " << loadedDonations[i].quantity
            << std::endl;
    }

    
    saveDonationsJSON(donations, 5);

    Donation jsonDonations[10];

    int jsonCount = loadDonationsJSON(jsonDonations, 10);

    std::cout << "\nJSON DOSYASINDAN OKUNAN BAGISLAR:\n";

    for (int i = 0; i < jsonCount; i++)
    {
        std::cout << "ID: " << jsonDonations[i].id
            << " | Urun: " << jsonDonations[i].foodName
            << " | Miktar: " << jsonDonations[i].quantity
            << std::endl;
    }

    quickSort(donations, 0, 4);

    std::cout << "\nMiktara gore siralanmis bagislar:\n";

    for (int i = 0; i < 5; i++)
    {
        std::cout << donations[i].foodName
            << " - " << donations[i].quantity << std::endl;
    }

    Donation dateDonations[5] = {
    {40, "ABC Firini", "Ekmek", 40, "2026-12-20", "Kadikoy"},
    {20, "Market A", "Sut", 15, "2026-12-21", "Besiktas"},
    {60, "Market B", "Sebze", 30, "2026-12-19", "Uskudar"},
    {10, "ABC Firini", "Meyve", 20, "2026-12-23", "Kadikoy"},
    {30, "Market C", "Peynir", 10, "2026-12-22", "Sisli"}
    };

    mergeSort(dateDonations, 0, 4);

    std::cout << "\nSon kullanma tarihine gore siralama:\n";

    for (int i = 0; i < 5; i++)
    {
        std::cout << dateDonations[i].foodName
            << " - " << dateDonations[i].expirationDate << std::endl;
    }

    std::cout << "FOODBRIDGE - BAGIS LISTESI\n\n";


    Donation searchDonations[5] = {
        {10, "ABC Firini", "Meyve", 20, "2026-12-23", "Kadikoy"},
        {20, "Market A", "Sut", 15, "2026-12-21", "Besiktas"},
        {30, "Market C", "Peynir", 10, "2026-12-22", "Sisli"},
        {40, "ABC Firini", "Ekmek", 40, "2026-12-20", "Kadikoy"},
        {60, "Market B", "Sebze", 30, "2026-12-19", "Uskudar"}
    };

    int result = binarySearch(searchDonations, 5, 40);

    std::cout << "\nBinary Search sonucu:\n";

    if (result != -1)
    {
        std::cout << "Bagis bulundu!\n";
        std::cout << "Urun: "
            << searchDonations[result].foodName << std::endl;
    }
    else
    {
        std::cout << "Bagis bulunamadi.\n";
    }


    tree.display();

    Donation found;

    std::cout << "\nBagis arama sonucu:\n";

    if (tree.search(30, found))
    {
        std::cout << "Bagis bulundu!\n";
        std::cout << "ID: " << found.id << std::endl;
        std::cout << "Urun: " << found.foodName << std::endl;
        std::cout << "Miktar: " << found.quantity << std::endl;
    }
    else
    {
        std::cout << "Bagis bulunamadi.\n";
    }


    DonationStack undoHistory;

    undoHistory.push(d1);
    undoHistory.push(d2);
    undoHistory.push(d3);

    std::cout << "\nUNDO TESTI:\n";
  
    Donation lastDonation;

    if (undoHistory.pop(lastDonation))
    {
        std::cout << "Geri alinan bagis: "
            << lastDonation.foodName << std::endl;

        tree.remove(lastDonation.id);
    }
    else
    {
        std::cout << "Geri alinacak bagis yok.\n";
    }


    std::cout << "\nUNDO SONRASI AVL AGACI:\n";
    tree.display();

    Graph graph;

    int firin = graph.addCenter("Firin");
    int depo = graph.addCenter("Depo");
    int yardimMerkezi = graph.addCenter("Yardim Merkezi");

    graph.addRoad(firin, depo, 5);
    graph.addRoad(depo, yardimMerkezi, 3);
    graph.addRoad(firin, yardimMerkezi, 10);

    std::cout << "\nMERKEZLER VE YOLLAR:\n";
    graph.display();
    std::cout << "\nFIRINDAN ULASILABILEN MERKEZLER:\n";
    graph.bfs(firin);
    std::cout << "\nFIRINDAN YARDIM MERKEZINE ROTA:\n";
    graph.dijkstra(firin, yardimMerkezi);

    std::cout << "\nProgrami kapatmak icin Enter'a basin.";
    std::cin.get();

    return 0;
}
