# FoodBridge – Akıllı Gıda Kurtarma ve Bağış Dağıtım Sistemi

## Proje Hakkında

FoodBridge, ihtiyaç fazlası gıdaların bağışlanmasını ve ihtiyaç sahiplerine ulaştırılmasını kolaylaştırmak amacıyla geliştirilmiş bir gıda bağış ve dağıtım sistemidir.

Proje, veri yapıları ve algoritmalar kullanılarak bağış kayıtlarının yönetilmesini, aranmasını, sıralanmasını ve dağıtım merkezleri arasındaki en kısa rotanın bulunmasını sağlar.

## Kullanılan Teknolojiler

- C++
- Visual Studio
- Git ve GitHub

## Kullanılan Veri Yapıları ve Algoritmalar

| Veri yapısı / Algoritma | Kullanım amacı |
|---|---|
| AVL Tree | Bağışları saklama, listeleme ve arama |
| Quick Sort | Bağışları miktara göre sıralama |
| Merge Sort | Bağışları son kullanma tarihine göre sıralama |
| Binary Search | ID üzerinden bağış arama |
| Stack | Son eklenen bağışı geri alma (Undo) |
| Queue | BFS algoritmasında merkezleri sırayla dolaşma |
| BFS | Dağıtım merkezlerini dolaşma |
| Dijkstra | Merkezler arasındaki en kısa rotayı bulma |

## Sistem Özellikleri

- Yeni bağış ekleme
- Bağışları listeleme
- ID ile bağış arama
- Miktara göre sıralama
- Son kullanma tarihine göre sıralama
- Son eklenen bağışı geri alma
- Dağıtım merkezlerini görüntüleme
- BFS ile merkezleri dolaşma
- Dijkstra ile en kısa rotayı bulma
- CSV dosyasına kaydetme ve dosyadan okuma
- JSON dosyasına kaydetme ve dosyadan okuma

## Dosya Yapısı

- `FoodBridge.cpp` – Ana menü ve program akışı
- `Donation.h` – Bağış veri yapısı
- `AVLTree.h / AVLTree.cpp` – AVL ağacı işlemleri
- `Sorting.h / Sorting.cpp` – Sıralama algoritmaları
- `Search.h / Search.cpp` – Binary Search
- `Stack.h / Stack.cpp` – Stack ve Undo işlemleri
- `Queue.h / Queue.cpp` – Queue veri yapısı
- `Graph.h / Graph.cpp` – Graf, BFS ve Dijkstra işlemleri
- `FileManager.h / FileManager.cpp` – CSV ve JSON işlemleri

## Kurulum ve Çalıştırma

1. Bu depoyu bilgisayarınıza klonlayın.
2. FoodBridge projesini Visual Studio ile açın.
3. Projeyi derleyin.
4. Programı çalıştırarak ana menü üzerinden işlemleri gerçekleştirin.

## Proje Ekibi

FoodBridge projesi, veri yapıları ve algoritmalar dersi kapsamında ekip çalışmasıyla geliştirilmiştir.
