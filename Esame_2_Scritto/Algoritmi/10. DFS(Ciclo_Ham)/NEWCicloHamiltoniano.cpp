#include <iostream>
#include <fstream>
#include <vector>
#include <stack>

using namespace std;

const int WHITE = 0;
const int GRAY = 1;
const int BLACK = 2;
const int INF = 999999;

//classe Nodo
template <typename T>
class Node
{
public:
	T val;
	int color;
	int d;
	int f;
	Node<T>* pi;
	int id;
	
	Node(T v) : val(v), color(WHITE), d(INF), f(0), pi(nullptr), id(-1) {}

};

//classe Edge
template <typename T>
class Edge
{

public:
	Node<T>* u;
	Node<T>* v;
	int w;
	
	Edge(Node<T>* src, Node<T>* dst, int weight = 1) : u(src), v(dst), w(weight) {}

};


//classe Grafo
template <typename T>
class Grafo
{

public:
	vector<Node<T>*> V;
	vector<Edge<T>*> E;
	vector<vector<pair<Node<T>*, int>>> Adj;
	int time;
	
	Grafo() : V(), E(), Adj(), time(0) {}


	void AddNode(Node<T>* u)
	{
		u->id = V.size();
		V.push_back(u);
		Adj.resize(V.size());	
	}
	
	void AddEdge(Node<T>* u, Node<T>* v, int w = 1, bool directed = true)
	{
		E.push_back(new Edge<T>(u,v,w));
		Adj[u->id].push_back({v,w});
		
		if(!directed)
		{
			Adj[v->id].push_back({u,w});
		}
	}
	
	void LoadFromFile(ifstream& in)
	{
		int N, M;
		
		in >> N >> M;
		
		for(int i = 0; i<N; i++)
		{
			AddNode(new Node<T>(i));
		}
		
		for(int i = 0; i<M; i++)
		{
			int u,v,w;
			in >> u >> v >> w;
			
			AddEdge(V[u], V[v], w, true);
		}
	
	}
	
	void TopOrder()
	{
		stack<Node<T>*> L;
	
		for(Node<T>* u : V)
		{
			u->color = WHITE;
			u->pi = nullptr;
			u->d = 0;
		}
		time = 0;
		
		for(Node<T>* u : V)
		{
			if(u->color == WHITE)
				DFS_VISIT(u,L);
		}
		
		vector<Node<T>*> order;
		while(!L.empty())
		{
			order.push_back(L.top());
			L.pop();
			
		}
		
		ofstream out("OUT2.txt");
		if(!out)
		{
			cerr<<"Errore scrittura file Out.txt"<<endl;
			exit(1);
		}
		
		for(Node<T>* u : order)
		{
			out<<"Nodo: "<<u->val<<", d: "<<u->d<<", f: "<<u->f<<", Predecessore: ";
			if(u->pi != nullptr)
			{
				out<<u->pi->val<<endl;
			}
			else
				out<<"NIL"<<endl;
		}
		out.close();
	
	}
	
	void DFS_VISIT(Node<T>* u, stack<Node<T>*>& L)
	{
		time++;
		u->d = time;
		u->color = GRAY;
		
		for(auto edge : Adj[u->id])
		{
			Node<T>* v = edge.first;
			if(v->color == WHITE)
			{
				v->pi = u;
				DFS_VISIT(v, L);
			}
		
		}
		time++;
		u->f = time;
		u->color = BLACK;
		L.push(u);
	
	}
	
	
	// Metodo principale: avvia la ricerca di un ciclo hamiltoniano e lo restituisce
	// (ritorna un vettore vuoto se il ciclo non esiste)
	vector<Node<T>*> HamCycle()
	{
		// Se il grafo non ha nodi, non può esistere un ciclo
		if (V.empty()) return {};

		// Vettore per tenere traccia dei nodi già visitati nel cammino corrente
		vector<bool> visited(V.size(), false);

		// Cammino corrente: partiamo sempre da V[0] (in un ciclo il punto di partenza è indifferente)
		vector<Node<T>*> path = {V[0]};
		visited[V[0]->id] = true;

		// Avvia il backtracking: u = nodo corrente (V[0]), start = nodo di partenza (V[0])
		if (HamCycleUtil(V[0], V[0], visited, path))
		{
			path.push_back(V[0]); // Chiude il ciclo riaggiungendo il nodo iniziale in fondo
			return path;
		}

		return {}; // Nessun ciclo trovato: restituisce un vettore vuoto
	}

	// Funzione ricorsiva di backtracking che costruisce il ciclo passo dopo passo
	bool HamCycleUtil(Node<T>* u, Node<T>* start, vector<bool>& visited, vector<Node<T>*>& path)
	{
		// Caso base: abbiamo inserito tutti i nodi del grafo nel cammino
		if (path.size() == V.size())
		{
			// Verifica se esiste un arco dall'ultimo nodo 'u' che ritorna a 'start'
			for (auto edge : Adj[u->id])
				if (edge.first == start) return true; // Ciclo completato!

			return false; // Non c'è arco di chiusura: questo cammino non forma un ciclo
		}

		// Caso ricorsivo: prova a estendere il cammino verso ogni vicino di 'u'
		for (auto edge : Adj[u->id])
		{
			Node<T>* v = edge.first;

			// Se il vicino 'v' non è ancora nel cammino corrente
			if (!visited[v->id])
			{
				// Sceglie 'v': lo segna come visitato e lo aggiunge al cammino
				visited[v->id] = true;
				path.push_back(v);

				// Continua ricorsivamente da 'v': se porta a una soluzione, propaga true
				if (HamCycleUtil(v, start, visited, path)) return true;

				// Backtrack: questa strada non ha funzionato, annulla la scelta
				visited[v->id] = false;
				path.pop_back();
			}
		}

		return false; // Nessun vicino porta a un ciclo hamiltoniano
	}


};


int main()
{
	
	ifstream file("Ham.txt");
	if(!file)
	{
		cerr<<"Errore lettura file GRP.txt"<<endl;
		exit(1);
	}
	
	Grafo<int> G;
	G.LoadFromFile(file);
	file.close();
	
	G.TopOrder();
	
	vector<Node<int>*> cycle = G.HamCycle();

	if (!cycle.empty())
	{
  	  cout << "Ciclo Hamiltoniano trovato: ";
  	  for (size_t i = 0; i < cycle.size(); i++)
        	cout << cycle[i]->val << (i + 1 < cycle.size() ? " -> " : "\n");
	}
	else
	{
	    cout << "Nessun ciclo hamiltoniano trovato." << endl;
	}





	return 0;

}


























