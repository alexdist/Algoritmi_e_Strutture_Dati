#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

///////////////////////// GRAFI NON ORIENTATI /////////////////////////////////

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

//classe Arco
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
	
	Node<T>* GetOrCreateNode(T val)
	{
		//Se il nodo esiste già lo restituisco
		for(Node<T>* u : V)
		{
			if(u->val == val)
				return u;
		}
		
		//altrimenti lo creo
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
	
	void LoadFromFile(ifstream& in)
	{
		size_t N, M;
		
		in >> N >> M;
		
		for(size_t i = 0; i<M; i++)
		{
			T u,v;
			int w;
			
			in >> u >> v >> w;
			
			Node<T>* nodeu = GetOrCreateNode(u);
			Node<T>* nodev = GetOrCreateNode(v);
			
			AddEdge(nodeu,nodev,w,false);
		}
	
	}


vector<vector<Node<T>*>> FindCycles()
{
	
	for(Node<T>* u : V)
	{
		u->color = WHITE;
		u->pi = nullptr;
	}
	time = 0;
	
	vector<vector<Node<T>*>> allCycles;
	
	for(Node<T>* u : V)
	{
		if(u->color == WHITE)
		{
			DFS_VISIT(u, allCycles);
		}
	}
	return allCycles;
}

void DFS_VISIT(Node<T>* u, vector<vector<Node<T>*>>& allCycles)
{
	time++;
	u->d = time;
	u->color = GRAY;
	
	for(auto edge : Adj[u->id])
	{
		Node<T>* v = edge.first;
		
		if(u == v)
		{
			allCycles.push_back({u,u});
		}
		else if(v->color == WHITE)
		{
			v->pi = u;
			DFS_VISIT(v, allCycles);
		}
		else if(v->color == GRAY && v != u->pi)
		{
			vector<Node<T>*> cycle;
			Node<T>* curr = u;
			
			while(curr != nullptr && curr != v)
			{
				cycle.push_back(curr);
				curr = curr->pi;
			}
			cycle.push_back(v);
			
			reverse(cycle.begin(), cycle.end());
			cycle.push_back(v); //richiude il ciclo: v-> ... -> u ->v
			allCycles.push_back(cycle);
		}
	}	
	
	time++;
	u->f = time;
	u->color = BLACK;

}

void PrintCycles(const vector<vector<Node<T>*>>& allCycles)
{
    if(allCycles.empty())
    {
        cout << "Nessun ciclo trovato." << endl;
        return;
    }

    for(size_t i = 0; i < allCycles.size(); i++)
    {
        cout << "Ciclo " << i + 1 << ": ";
        for(size_t j = 0; j < allCycles[i].size(); j++)
        {
            cout << allCycles[i][j]->val;
            if(j + 1 < allCycles[i].size())
                cout << " -> ";
        }
        cout << endl;
    }
}


	
};

int main()
{
	
	ifstream file("GRP2.txt");
	if(!file)
	{
		cerr<<"Errore file input"<<endl;
		exit(1);
		
	}
	
	Grafo<int> G;
	G.LoadFromFile(file);
	file.close();
	
	
	vector<vector<Node<int>*>> Cycles;
	Cycles = G.FindCycles();
	
	G.PrintCycles(Cycles);
	


	return 0;
}




















