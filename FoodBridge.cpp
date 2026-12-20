
#include <iostream>
#include <algorithm>
#include <limits>
#include "Donation.h"
#include "AVLTree.h"
#include "Sorting.h"
#include "Search.h"
#include "Stack.h"
#include "FileManager.h"
#include "Graph.h"
#include "Queue.h"

void showMenu()
{
    std::cout << "\n====================================\n";
    std::cout << "           FOODBRIDGE\n";
    std::cout << "    GIDA BAGIS VE DAGITIM SISTEMI\n";
    std::cout << "====================================\n";
    std::cout << "1. Yeni bagis ekle\n";
    std::cout << "2. Bagislari listele (AVL)\n";
    std::cout << "3. ID ile bagis ara (AVL)\n";
    std::cout << "4. Miktara gore sirala (Quick Sort)\n";
    std::cout << "5. Tarihe gore sirala (Merge Sort)\n";
    std::cout << "6. Binary Search ile bagis ara\n";
    std::cout << "7. Son eklenen bagisi geri al\n";
    std::cout << "8. Dagitim merkezlerini goster\n";
    std::cout << "9. BFS ile merkezleri dolas\n";
    std::cout << "10. Dijkstra ile en kisa rota\n";
    std::cout << "11. CSV dosyasina kaydet\n";
    std::cout << "12. CSV dosyasini oku\n";
    std::cout << "13. JSON dosyasina kaydet\n";
    std::cout << "14. JSON dosyasini oku\n";
    std::cout << "0. Cikis\n";
    std::cout << "====================================\n";
    std::cout << "Seciminiz: ";
}

void printDonations(Donation donations[], int count)
{
    if (count == 0)
    {
        std::cout << "Bagis bulunmuyor.\n";
        return;
    }

    for (int i = 0; i < count; i++)
    {
        std::cout << "ID: " << donations[i].id
            << " | Urun: " << donations[i].foodName
            << " | Miktar: " << donations[i].quantity
            << " | SKT: " << donations[i].expirationDate
            << std::endl;
    }
}

int main()
{
    AVLTree tree;
    DonationStack undoHistory;
    Graph graph;

    const int MAX_DONATIONS = 100;

    Donation donations[MAX_DONATIONS] = {
        {40, "ABC Firini", "Ekmek", 40, "2026-12-20", "Kadikoy"},
        {20, "Market A", "Sut", 15, "2026-12-21", "Besiktas"},
        {60, "Market B", "Sebze", 30, "2026-12-22", "Uskudar"},
        {10, "ABC Firini", "Meyve", 20, "2026-12-23", "Kadikoy"},
        {30, "Market C", "Peynir", 10, "2026-12-24", "Sisli"}
    };

    int count = 5;

    for (int i = 0; i < count; i++)
    {
        tree.insert(donations[i]);
    }

    int firin = graph.addCenter("Firin");
    int depo = graph.addCenter("Depo");
    int yardimMerkezi = graph.addCenter("Yardim Merkezi");

    graph.addRoad(firin, depo, 5);
    graph.addRoad(depo, yardimMerkezi, 3);
    graph.addRoad(firin, yardimMerkezi, 10);

    int choice = -1;

    do
    {
        showMenu();

        if (!(std::cin >> choice))
        {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Gecersiz secim!\n";
            continue;
        }

        switch (choice)
        {
        case 1:
        {
            if (count >= MAX_DONATIONS)
            {
                std::cout << "Bagis kapasitesi dolu!\n";
                break;
            }

            int id, quantity;
            std::string donor, food, date, location;

            std::cout << "Bagis ID: ";
            if (!(std::cin >> id))
            {
                std::cin.clear();
                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Gecersiz ID!\n";
                break;
            }

            Donation found;

            if (tree.search(id, found))
            {
                std::cout << "Bu ID zaten mevcut!\n";
                break;
            }

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Bagisci adi: ";
            std::getline(std::cin, donor);

            std::cout << "Urun adi: ";
            std::getline(std::cin, food);

            std::cout << "Miktar: ";
            if (!(std::cin >> quantity) || quantity <= 0)
            {
                std::cin.clear();
                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Gecersiz miktar!\n";
                break;
            }

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Son kullanma tarihi (YYYY-MM-DD): ";
            std::getline(std::cin, date);

            for (char& ch : date)
            {
                if (ch == ' ')
                {
                    ch = '-';
                }
            }

            std::cout << "Konum: ";
            std::getline(std::cin, location);

            Donation newDonation = {
                id, donor, food, quantity, date, location
            };

            donations[count] = newDonation;
            count++;

            tree.insert(newDonation);
            undoHistory.push(newDonation);

            std::cout << "Bagis basariyla eklendi!\n";
            break;
        }

        case 2:
        {
            std::cout << "\nBAGIS LISTESI:\n";
            tree.display();
            break;
        }

        case 3:
        {
            int id;
            Donation found;

            std::cout << "Aranacak bagis ID: ";
            if (!(std::cin >> id))
            {
                std::cin.clear();
                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Gecersiz ID!\n";
                break;
            }

            if (tree.search(id, found))
            {
                std::cout << "Bagis bulundu!\n";
                printDonations(&found, 1);
            }
            else
            {
                std::cout << "Bagis bulunamadi.\n";
            }

            break;
        }

        case 4:
        {
            if (count > 1)
                quickSort(donations, 0, count - 1);

            std::cout << "\nMIKTARA GORE SIRALAMA:\n";
            printDonations(donations, count);
            break;
        }

        case 5:
        {
            if (count > 1)
                mergeSort(donations, 0, count - 1);

            std::cout << "\nTARIHE GORE SIRALAMA:\n";
            printDonations(donations, count);
            break;
        }

        case 6:
        {
            int id;

            std::cout << "Aranacak bagis ID: ";
            if (!(std::cin >> id))
            {
                std::cin.clear();
                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Gecersiz ID!\n";
                break;
            }

            std::sort(donations, donations + count,
                [](const Donation& a, const Donation& b)
                {
                    return a.id < b.id;
                });

            int result = binarySearch(donations, count, id);

            if (result != -1)
            {
                std::cout << "Bagis bulundu!\n";
                printDonations(&donations[result], 1);
            }
            else
            {
                std::cout << "Bagis bulunamadi.\n";
            }

            break;
        }

        case 7:
        {
            Donation lastDonation;

            if (undoHistory.pop(lastDonation))
            {
                tree.remove(lastDonation.id);

                for (int i = 0; i < count; i++)
                {
                    if (donations[i].id == lastDonation.id)
                    {
                        for (int j = i; j < count - 1; j++)
                        {
                            donations[j] = donations[j + 1];
                        }

                        count--;
                        break;
                    }
                }

                std::cout << "Geri alinan bagis: "
                    << lastDonation.foodName << std::endl;
            }
            else
            {
                std::cout << "Geri alinacak bagis yok.\n";
            }

            break;
        }

        case 8:
        {
            graph.display();
            break;
        }

        case 9:
        {
            graph.bfs(firin);
            break;
        }

        case 10:
        {
            graph.dijkstra(firin, yardimMerkezi);
            break;
        }

        case 11:
        {
            saveDonations(donations, count);
            std::cout << "CSV kaydetme islemi tamamlandi.\n";
            break;
        }

        case 12:
        {
            Donation loaded[MAX_DONATIONS];

            int loadedCount =
                loadDonations(loaded, MAX_DONATIONS);

            std::cout << "\nCSV DOSYASINDAKI BAGISLAR:\n";
            printDonations(loaded, loadedCount);
            break;
        }

        case 13:
        {
            saveDonationsJSON(donations, count);
            std::cout << "JSON kaydetme islemi tamamlandi.\n";
            break;
        }

        case 14:
        {
            Donation loaded[MAX_DONATIONS];

            int loadedCount =
                loadDonationsJSON(loaded, MAX_DONATIONS);

            std::cout << "\nJSON DOSYASINDAKI BAGISLAR:\n";
            printDonations(loaded, loadedCount);
            break;
        }

        case 0:
        {
            std::cout << "FoodBridge kapatiliyor...\n";
            break;
        }

        default:
        {
            std::cout << "Gecersiz secim!\n";
            break;
        }
        }

    } while (choice != 0);

    return 0;
}
