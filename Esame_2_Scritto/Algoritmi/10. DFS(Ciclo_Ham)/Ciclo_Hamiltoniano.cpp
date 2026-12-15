// Metodo ausiliario ricorsivo (Backtracking DFS)
bool Hamiltonian_VISIT(Node<T>* u, Node<T>* start, vector<Node<T>*>& path)
{
    u->color = GRAY;
    path.push_back(u);

    // Caso base: abbiamo visitato tutti gli N nodi del grafo
    if (path.size() == V.size())
    {
        // Controlla se esiste un arco di ritorno dall'ultimo nodo 'u' al nodo di partenza 'start'
        for (auto edge : Adj[u->id])
        {
            if (edge.first == start)
            {
                path.push_back(start); // Chiude il ciclo
                return true;
            }
        }
    }
    else
    {
        // Continua ad esplorare i vicini non ancora visitati nel cammino corrente
        for (auto edge : Adj[u->id])
        {
            Node<T>* v = edge.first;
            if (v->color == WHITE)
            {
                if (Hamiltonian_VISIT(v, start, path))
                    return true;
            }
        }
    }

    // Backtracking: questo ramo non porta a un ciclo hamiltoniano, ripristina lo stato
    u->color = WHITE;
    path.pop_back();
    return false;
}

// Metodo pubblico da chiamare nel main()
void FindHamiltonianCycle()
{
    if (V.size() < 3)
    {
        cout << "Nessun ciclo hamiltoniano (servono almeno 3 nodi)" << endl;
        return;
    }

    for (Node<T>* u : V)
    {
        u->color = WHITE;
    }

    vector<Node<T>*> path;
    Node<T>* start = V[0]; // In un ciclo hamiltoniano si può partire da qualsiasi nodo (es. V[0])

    if (Hamiltonian_VISIT(start, start, path))
    {
        cout << "Ciclo Hamiltoniano trovato: ";
        for (size_t i = 0; i < path.size(); i++)
        {
            cout << path[i]->val;
            if (i < path.size() - 1) cout << " -> ";
        }
        cout << endl;
    }
    else
    {
        cout << "Nessun ciclo hamiltoniano trovato" << endl;
    }
}