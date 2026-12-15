// Dentro class Grafo:
public:
	vector<Node<T>*> V;
	vector<Edge<T>*> E;
	vector<vector<pair<Node<T>*, int>>> Adj;
	int time;
	int cycles; // Contatore dei cicli

	Grafo() : time(0), cycles(0) {}

	void LoadFromFile(ifstream& in)
	{
		int N, M;
		in >> N >> M;

		for(int i = 0; i < N; i++)
		{
			AddNode(new Node<T>(i));
		}

		for(int i = 0; i < M; i++)
		{
			int u, v, w;
			in >> u >> v >> w;

			AddEdge(V[u], V[v], w, false); // <--- 1. false = grafo non orientato
		}
	}

	void DFS()
	{
		for(Node<T>* u : V)
		{
			u->color = WHITE;
			u->pi = nullptr;
		}
		time = 0;
		cycles = 0;

		for(Node<T>* u : V)
		{
			if(u->color == WHITE)
			{
				DFS_VISIT(u);
			}
		}

		cout << "Numero di cicli: " << cycles << endl;

		ofstream out("OUT.txt");
		if(!out)
		{
			cerr << "Errore file output" << endl;
			exit(1);
		}

		for(Node<T>* u : V)
		{
			out << "Nodo: " << u->val << ", d: " << u->d << ", f: " << u->f << " Predecessore: ";
			if(u->pi != nullptr)
			{
				out << u->pi->val << endl;
			}
			else out << "NIL" << endl;
		}
	}

	void DFS_VISIT(Node<T>* u)
	{
		time++;
		u->color = GRAY;
		u->d = time;

		for(auto edge : Adj[u->id])
		{
			Node<T>* v = edge.first;
			if(v->color == WHITE)
			{
				v->pi = u;
				DFS_VISIT(v);
			}
			else if(v->color == GRAY && v != u->pi) // <--- 2. Esclude l'arco verso il padre
			{
				cycles++;
			}
		}

		time++;
		u->f = time;
		u->color = BLACK;
	}