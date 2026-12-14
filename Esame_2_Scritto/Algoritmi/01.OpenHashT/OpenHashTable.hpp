#ifndef OPEN_HASH_TABLE_HPP
#define OPEN_HASH_TABLE_HPP

#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

template <typename K, typename V>
struct Item
{
    K key;
    V val;
    Item(K k, V v) : key(k), val(v) {}
};

template <typename K, typename V>
class OpenHashTable
{
public:
    int m;
    vector<Item<K, V>*> T;
    Item<K, V>* DELETED;

    // Funzioni hash ausiliarie
    int h1(K k)
    {
        return (k % m + m) % m;
    }

    int h2(K k)
    {
        return 1 + ((k % (m - 1) + (m - 1)) % (m - 1));
    }

    // Sequenza di ispezione h(k, i) per i = 0, 1, ..., m-1
    int Hash(K k, int i)
    {
        // 1. Ispezione lineare:
        // return (h1(k) + i) % m;

        // 2. Ispezione quadratica:
        // int c1 = 1, c2 = 3;
        // return (h1(k) + c1 * i + c2 * i * i) % m;

        // 3. Doppio hashing (default):
        return (h1(k) + i * h2(k)) % m;
    }

    OpenHashTable(int dim) : m(dim), T(dim, nullptr)
    {
        DELETED = new Item<K, V>(K(), V()); // puntatore sentinella univoco
    }

    // Inserisce x nel primo slot NIL o DELETED; restituisce l'indice o -1 se piena
    int Insert(Item<K, V>* x)
    {
        for (int i = 0; i < m; i++)
        {
            int j = Hash(x->key, i);
            if (T[j] == nullptr || T[j] == DELETED)
            {
                T[j] = x;
                return j;
            }
        }
        cerr << "Errore: Hash table overflow" << endl;
        return -1;
    }

    // Ricerca per chiave: salta DELETED e si ferma su nullptr
    Item<K, V>* Search(K k)
    {
        for (int i = 0; i < m; i++)
        {
            int j = Hash(k, i);
            if (T[j] == nullptr)
                return nullptr;
            if (T[j] != DELETED && T[j]->key == k)
                return T[j];
        }
        return nullptr;
    }

    // Cancellazione per chiave: sostituisce con sentinella DELETED
    void Delete(K k)
    {
        for (int i = 0; i < m; i++)
        {
            int j = Hash(k, i);
            if (T[j] == nullptr)
                return;
            if (T[j] != DELETED && T[j]->key == k)
            {
                T[j] = DELETED;
                return;
            }
        }
    }

    // Caricamento coppie <chiave, valore> da file
    void LoadFromFile(ifstream& in)
    {
        K k;
        V v;
        while (in >> k >> v)
        {
            Insert(new Item<K, V>(k, v));
        }
    }

    void Print()
    {
        for (int i = 0; i < m; i++)
        {
            cout << "Slot [" << i << "]: ";
            if (T[i] == nullptr)
                cout << "NIL";
            else if (T[i] == DELETED)
                cout << "DELETED";
            else
                cout << "<" << T[i]->key << ", " << T[i]->val << ">";
            cout << endl;
        }
    }

    void OutputToFile(ofstream& out)
    {
        for (int i = 0; i < m; i++)
        {
            out << "Slot [" << i << "]: ";
            if (T[i] == nullptr)
                cout << "NIL";
            else if (T[i] == DELETED)
                cout << "DELETED";
            else
                cout << "<" << T[i]->key << ", " << T[i]->val << ">";
            out << endl;
        }
    }
};

#endif