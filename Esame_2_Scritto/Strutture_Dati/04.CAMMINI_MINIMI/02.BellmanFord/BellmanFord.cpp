#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

const int WHITE = 0;
const int GRAY = 1;
const int BLACK = 2;
const int INF = 999999;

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

template <typename T>
class Edge
{
public:
	Node<T>* u;
	Node<T>* v;
	int w;
	
	Edge(Node<T>* src, Node<T>* dst, int weight = 1) : u(src), v(dst), w(weight) {}

};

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
	
	 // Restituisce il nodo se esiste già in V, altrimenti lo crea
    Node<T>* GetOrCreateNode(T val)
    {
        for(Node<T>* u : V)
        {
            if(u->val == val)
                return u;
        }

        Node<T>* nuovo = new Node<T>(val);
        AddNode(nuovo);
        return nuovo;
    }
	
	void AddEdge(Node<T>* u, Node<T>* v, int w = 1, bool directed = true)
	{
		E.push_back(new Edge<T>(u,v,w));
		Adj[u->id].push_back({v,w});
		
		if(!directed && u != v)
		{
			Adj[v->id].push_back({u,w});
		}
	}
	
	
	
	 // Caso standard: file con "N M" seguito da M righe "u v w"
    // Funziona con 0..N-1, numeri sparsi e stringhe
    void LoadFromFile(ifstream& in, bool directed = true)
    {
        size_t N, M;
        in >> N >> M;

        for(size_t i = 0; i < M; i++)
        {
            T u, v;
            int w;
            in >> u >> v >> w;

            Node<T>* nodeu = GetOrCreateNode(u);
            Node<T>* nodev = GetOrCreateNode(v);
            AddEdge(nodeu, nodev, w, directed);
        }

        if(V.size() != N)
            cout << "Attenzione: size di V (" << V.size() << ") diverso da N (" << N << ")!" << endl;
    }
	
	void Initialize_Single_Source(Node<T>* s)
{
	for(Node<T>* u : V)
	{
		u->d = INF;
		u->pi = nullptr;
	
	}
	
	s->d = 0;
	s->pi = nullptr;
}

bool Relax(Node<T>* u, Node<T>* v, int w)
{
	
	if(u->d != INF && v->d > w + u->d)
	{
		v->d = w + u->d;
		v->pi = u;
		return true;
	}
	return false;
}

bool Bellman_Ford(Node<T>* s)
{
	Initialize_Single_Source(s);
	
	for(size_t i = 0; i<V.size()-1; i++)
	{
		for(Node<T>* u : V)
		{
			for(auto edge : Adj[u->id])
			{
				Node<T>* v = edge.first;
				int w = edge.second;
				
				Relax(u,v,w);
			}
		}
	}
	
	for(Node<T>* u : V)
	{
		for(auto edge : Adj[u->id])
		{
			Node<T>* v = edge.first;
			int w = edge.second;
			
			if(u->d != INF && v->d > w + u->d)
			{
				return false;
			}
		}
	}
	return true;
}

void PrintBellmanFord(Node<T>* s)
{
    cout << "Cammini minimi (Bellman-Ford) da " << s->val << ":" << endl;
    for(Node<T>* u : V)
    {
        cout << "Nodo " << u->val << " -> d = ";
        if(u->d == INF)
        {
            cout << "INF";
        }
        else
        {
            cout << u->d << " | percorso: ";
            PrintPath(s, u);
        }

        if(u->pi != nullptr)
            cout << " (padre: " << u->pi->val << ")";

        cout << endl;
    }
}


void PrintPath(Node<T>* s, Node<T>* v)
{
    if(v == s)
        cout << s->val;
    else if(v->pi == nullptr)
        cout << "Nessun cammino da " << s->val << " a " << v->val;
    else
    {
        PrintPath(s, v->pi);
        cout << " -> " << v->val;
    }
}



};

int main()
{
	ifstream file("StressTest.txt");
	if(!file)
	{
		cerr<<"Errore file input"<<endl;
		exit(1);
	}
	
	Grafo<int> G;

	G.LoadFromFile(file);
	file.close();
	if(!G.Bellman_Ford(G.V[0]))
	{
		cout<<"Rilevato ciclo negativo!"<<endl;
		
	}
	else{
	G.PrintBellmanFord(G.V[0]);
	}

	return 0;
}
























