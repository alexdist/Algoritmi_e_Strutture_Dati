#include <iostream>
#include <fstream>
#include <vector>
#include <string>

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
	
	Node(T v) : val(v), color(WHITE), d(INF), f(0), pi(nullptr) {}


};

//classe Edge (Arco)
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
		Adj.resize(V.size());
		V.push_back(u);
	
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
		if(!in)
		{
			cerr<<"Errore lettura file input"<<endl;
			exit(1);
		}
		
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
	
	void OutToFile(ofstream& out)
	{
		if(!out)
		{
			cerr<<"Errore apertura file Out"<<endl;
			exit(1);
		}
		
		for(Node<T>* u : V)
		{
			out<<"Nodo: "<<u->id<<", d: "<<u->d<<", f: "<<u->f<<"Predecessore: ";
			if(u->pi != nullptr)
			{
				out<<u->pi->val<<endl;
			}
			else
				out<<"NIL"<<endl;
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
		
		for(Node<T>* u : V)
		{
			if(u->color == WHITE)
				DFS_VISIT(u);
		}
	
	}
	
	void DFS_VISIT(Node<T>* u)
	{
		
		time++;
		u->d = time;
		u->color = GRAY;
		
		for(auto edge : Adj[u->id])
		{
			Node<T>* v = edge.first;
			if(v->color == WHITE)
			{
				cout<<"("<<u->val<<" -> "<<v->val<<"): Arco D'albero"<<endl;
				v->pi = u;
				DFS_VISIT(v);
				
			}
			else if(v->color == GRAY)
			{
				cout<<"("<<u->val<<" -> "<<v->val<<"): Arco All'indietro"<<endl;
			}
			else if(v->color == BLACK && u->d < v->d)
			{
				cout<<"("<<u->val<<" -> "<<v->val<<"): Arco in Avanti"<<endl;
			}
			else
			{
				cout<<"("<<u->val<<" -> "<<v->val<<"): Arco Trasversale"<<endl;
			}
		}
		
		time++;
		u->f = time;
		u->color = BLACK;
	
	
	}
	
	
	
	
	
	
	
	
	
	
	
	
	
	
};






