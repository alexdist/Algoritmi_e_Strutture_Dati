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
class Node{

public:
	T val;
	int color;
	int d;
	int f;
	Node<T>* pi;
	int id;
	
	Node(T v): val(v), color(WHITE), d(INF), f(0), pi(nullptr) {}


};

//classe Edge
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
	
	Grafo() : time(0) {}
	
	
	void AddNode(Node<T>* u)
	{
		u->id = V.size();
		V.push_back(u);
		Adj.resize(V.size());
	}
	
	void AddEdge(Node<T>* u, Node<T>* v, int w = 1, bool directed = true)
	{
		E.push_back(new Edge<T>(u, v, w));
		Adj[u->id].push_back({v, w});
		
		if(!directed)
		{
			Adj[u->id].push_back({u, w});
		}
	}
	
	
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
			
			AddEdge(V[u], V[v], w, true);
		}
	}
	
	
	vector<Node<T>*> TopologicalSort()
	{
		stack<Node<T>*> L;
	
		for(Node<T>* u : V)
		{
			u->color = WHITE;
			u->pi = nullptr;
		}
		
		time = 0;
		
		for(Node<T>* u : V)
		{
			if(u->color == WHITE)
				DFS_VISIT(u, L);
		}
		
		vector<Node<T>*> order;
		while(!L.empty())
		{
			order.push_back(L.top());
			L.pop();
		}
		
		return order;
	
	}
	
	void DFS_VISIT(Node<T>* u, stack<Node<T>*>& L)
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
				DFS_VISIT(v, L);
			}
		}
		
		time++;
		u->color = BLACK;
		u->f = time;
		L.push(u);
	
	
	}


};





















