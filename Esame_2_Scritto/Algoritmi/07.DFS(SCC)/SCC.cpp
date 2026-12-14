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
	
	Node(T v) : val(v), color(WHITE), d(INF), f(0), pi(nullptr) {}

};

//Classe Arco
template <typename T>
class Edge
{

public:
	Node<T>* u;
	Node<T>* v;
	int w;
	
	Edge(Node<T>* src, Node<T>* dst, int weight = 1) : u(src), v(dst), w(weight) {}

};


//Classe Grafo
template <typename T>
class Grafo
{

public:
	vector<Node<T>*> V;
	vector<Edge<T>*> E;
	vector<vector<pair<Node<T>*, int>>> Adj;
	int time;
	
	Grafo() : time(0) {}
	
	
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
			int u, v, w;
			in >> u >> v >> w;
			
			AddEdge(V[u], V[v], w, true);
		}
	
	}

	vector<vector<Node<T>*>> SCC()
	{
		stack<Node<T>*> L;
		
		for(Node<T>* u : V)
		{
			u->color = WHITE;
			u->pi = nullptr;
		}
		time = 0;
		
		//Prima visita DFS
		for(Node<T>* u : V)
		{
			if(u->color == WHITE)
				DFS_VISIT(u, L);
		}
		
		//Creo GT e imposto timer
		Grafo<T> GT = CreateGT();
		GT.time = 0;
		
		//creo il vettore di vettori che conterra le SCC trovate
		vector<vector<Node<T>*>> sccList;
		
		while(!L.empty())
		{
			//estraggo il nodo in testa
			Node<T>* v = L.top();
			L.pop();
			
			//cerco lo stesso Nodo in GT
			Node<T>* vT = GT.V[v->id];
			
			//Se questo nodo è bianco e quindi non appartiene a nessuna SCC trovata
			if(vT->color == WHITE){
			
			//credo vettore che conterra l'SCC corrente
			vector<Node<T>*> comp;
			
			//Seconda visita DFS
			DFS_VISIT2(vT, GT, comp);
			
			//Aggiungo comp a sccList
			sccList.push_back(comp);
			}
		}
		return sccList;
	
	}
	
	Grafo<T> CreateGT()
	{
		Grafo<T> GT;
		
		//Inserisco nel GT tutti i nodi del grafo originale
		for(Node<T>* u : V)
		{
			GT.AddNode(new Node<T>(u->val));
		
		}
		
		//Inverto gli archi
		for(Edge<T>* e : E)
		{
			GT.AddEdge(GT.V[e->v->id], GT.V[e->u->id], e->w, true);
		}
		
		return GT;
	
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
				DFS_VISIT(v,L);
			}
		}
		time++;
		u->f = time;
		u->color = BLACK;
		L.push(u);
	
	}
	
	void DFS_VISIT2(Node<T>* u, Grafo<T>& GT, vector<Node<T>*>& comp)
	{
		GT.time++;
		u->d = GT.time;
		u->color = GRAY;
		comp.push_back(u);
		
		for(auto edge : GT.Adj[u->id])
		{
			Node<T>* v = edge.first;
			if(v->color == WHITE)
			{
				v->pi = u;
				DFS_VISIT2(v, GT, comp);
			}
		}
		GT.time++;
		u->f = GT.time;
		u->color = BLACK;
	
	
	}
	
	void Print(vector<vector<Node<T>*>> SCC)
	{
		for(size_t i = 0; i<SCC.size(); i++)
		{
			cout<<"SCC"<<i+1<<": ";
			
			for(Node<T>* u : SCC[i])
			{
				cout<<u->val<<" ";
			
			}
			cout<<endl;
		}
	
	}


};

int main()
{
	
	ifstream file("GRP.txt");
	if(!file)
	{
		cerr<<"Errore file input"<<endl;
		exit(1);
	}
	
	Grafo<int> G;
	G.LoadFromFile(file);
	file.close();
	
	vector<vector<Node<int>*>> SCC;
	
	SCC = G.SCC();
	
	G.Print(SCC);
	
	


	return 0;
}



























