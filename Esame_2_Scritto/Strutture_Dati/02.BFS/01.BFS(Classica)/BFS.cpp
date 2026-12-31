#include <iostream>
#include <fstream>
#include <vector>
#include <queue>

using namespace std;

///////////////////////// GRAFO NON ORIENTATO ////////////////////////////////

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
		
		if(!directed && u != v) //(u != v) -> // Evita di duplicare i cappi (u == v) nella lista di adiacenza dei grafi non orientati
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
			AddEdge(nodeu, nodev, w, false);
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
			cerr<<"Errore scrittura file OUT.txt"<<endl;
			exit(1);
		}
		
		for(Node<T>* u : V)
		{
			out<<"Nodo: "<<u->val<<", d: "<<u->d<<", Predecessore: ";
			if(u->pi != nullptr)
			{
				out<<u->pi->val<<endl;
			}
			else
				out<<"NIL"<<endl;
		}
	
	
	}

};



int main()
{
	ifstream file("StressTest.txt");
	if(!file)
	{
		cerr<<"Errore lettura file"<<endl;
		exit(1);
	}
	
	Grafo<int> G;
	G.LoadFromFile(file);
	file.close();
	
	G.BFS(G.V[0]);
	
	


}
















































