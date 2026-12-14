#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <queue>

using namespace std;

const int WHITE = 0;
const int GRAY = 1;
const int BLACK = 2;
const int INF = 999999;

//classe Nodo
template <typename T>
class Node{

public:
	T val;
	int id;
	int color;
	int d;
	int f;
	Node<T>* pi;
	
	Node(T v) : val(v), color(WHITE), d(INF), f(0), pi(nullptr) {} 

};

//Classe Edge
template <typename T>
class Edge{

public:
	
	Node<T>* u;
	Node<T>* v;
	int w;
	
	Edge(Node<T>* src, Node<T>* dst, int weight = 1) : u(src), v(dst), w(weight) {}	

};


//classe Grafo
template <typename T>
class Grafo{

public:

	vector<Node<T>*> V;
	vector<Edge<T>*> E;
	vector<vector<pair<Node<T>*, int>>> Adj;
	int time;

	Grafo() : time(0){}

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
	
	//Se nei file i nodi fossero numerati da 1 a N bisogna scrivere
	//AddNode(new Node<T>(i+1)) e AddEdge(V[u-1], V[v-1], w, false)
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
			int u,v,w;
			in >> u >> v >> w;
			AddEdge(V[u], V[v], w, false);
		}
	
	}
	
	void BFS(Node<T>* s)
	{
		for(Node<T>* u : V)
		{
			u->color = WHITE;
			u->d = INF;
			u->pi = nullptr;
		
		}
		
		s->color = GRAY;
		s->d = 0;
		s->pi = nullptr;
		
		queue<Node<T>*> Q;
		Q.push(s);
		
		while(!Q.empty())
		{
			Node<T>* u = Q.front();
			Q.pop();
			
			for(auto edge : Adj[u->id])
			{
				Node<T>* v = edge.first;
				if(v->color == WHITE)
				{
					v->color = GRAY;
					v->pi = u;
					v->d = u->d + 1;
					Q.push(v);
				}
			}
			u->color = BLACK;
		}
		
		ofstream out("OUT.txt");
		if(!out)
		{
			cerr<<"Errore nell'apertura del file OUT.txt"<<endl;
			exit(-1);
		}
		
		for(Node<T>* u : V)
		{
			out<<"Nodo: "<< u->val<<" | Distanza: " <<u->d<<" | Predecessore: ";
			if(u->pi != nullptr)
			{
			out<<u->pi->val<<endl;
			}
			else
				out<<"NIL"<<endl;
		}
		
		out.close();
	}
	
	vector<Node<T>*> Prim(Node<T>* r)
	{
		for(Node<T>* u : V)
		{
			u->color = WHITE;
			u->d = INF;
			u->pi = nullptr;
		}
		
		if(r != nullptr)
		{
			r->d = 0;
		}
		
		for(size_t i = 0; i < V.size(); i++)
		{
			//ExtractMin(Q): cerco il nodo u in Q (WHITE) con key[u] (d) minima
			Node<T>* u = nullptr;
			int minKey = INF;
			for(Node<T>* node : V)
			{
				if(node->color == WHITE && node->d < minKey)
				{
					minKey = node->d;
					u = node;
				}
			
			}
			
			if(u == nullptr) break; //Q vuoto o nodi restanti irraggiungibili
			
			u->color = BLACK; //rimuovo u da Q
			
			//for each v in Adj[u]
			for(auto edge : Adj[u->id])
			{
				Node<T>* v = edge.first;
				int w = edge.second;
				
				//if v in Q AND w(u,v) < key[v]
				if(v->color == WHITE && w < v->d)
				{
					v->pi = u;
					v->d = w;
				}
			}
		}
		return V;
	}
	
	void Print_mst()
	{
		int totalWeight = 0;
		for(Node<T>* u : V)
		{
			if(u->pi != nullptr)
			{
				cout<<"(" << u->pi->val << ", "<<u->val << ") peso: "<<u->d<<endl;
				totalWeight += u->d;
			}
		
		}
		cout<<"Peso totale MST: "<<totalWeight<<endl;
	
	}

};












