#ifndef CHAINED_HASH_TABLE_HPP
#define CHAINED_HASH_TABLE_HPP

#include <iostream>
#include <fstream>
#include <vector>
#include <list>

using namespace std;

template <typename K, typename V>
struct Item
{
    K key;
    V val;
    Item(K k, V v) : key(k), val(v) {}
};

template <typename K, typename V>
class ChainedHashTable
{
public:
    int m;
    vector<list<Item<K, V>*>> T;

    // Metodo della divisione (sicuro anche per chiavi negative)
    int Hash(K k)
    {
        return (k % m + m) % m;
    }

    ChainedHashTable(int dim) : m(dim), T(dim) {}

    // Inserimento in testa in O(1)
    void Insert(Item<K, V>* x)
    {
        int j = Hash(x->key);
        T[j].push_front(x);
    }

    // Ricerca per chiave: restituisce il puntatore all'elemento o nullptr
    Item<K, V>* Search(K k)
    {
        int j = Hash(k);
        for (Item<K, V>* x : T[j])
        {
            if (x->key == k)
                return x;
        }
        return nullptr;
    }

    // Cancellazione tramite puntatore all'elemento (come sul Cormen)
    void Delete(Item<K, V>* x)
    {
        if (x == nullptr) return;
        int j = Hash(x->key);
        T[j].remove(x);
    }

    // Cancellazione comoda anche per chiave
    void DeleteByKey(K k)
    {
        Item<K, V>* x = Search(k);
        if (x != nullptr)
            Delete(x);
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
            for (Item<K, V>* x : T[i])
                cout << "<" << x->key << ", " << x->val << "> -> ";
            cout << "NIL" << endl;
        }
    }

    void OutputToFile(ofstream& out)
    {
        for (int i = 0; i < m; i++)
        {
            out << "Slot [" << i << "]: ";
            for (Item<K, V>* x : T[i])
                out << "<" << x->key << ", " << x->val << "> -> ";
            out << "NIL" << endl;
        }
    }
};

#endif