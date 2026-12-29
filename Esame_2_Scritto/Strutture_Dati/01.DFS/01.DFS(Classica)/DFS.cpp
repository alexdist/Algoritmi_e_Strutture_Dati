#include <iostream>
#include <fstream>
#include <vector>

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
		//Se il Nodo esiste già lo restituisce
		for(Node<T>* u : V)
		{
			if(u->val == val)
				return u;
		}
		
		//Altrimenti lo crea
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
			T u, v;
			int w;
			
			in >> u >> v >> w;
			
			Node<T>* nodeu = GetOrCreateNode(u);
			Node<T>* nodev = GetOrCreateNode(v);
			AddEdge(nodeu, nodev, w, true);
			
		}
		
		if(V.size() != N)
		{
			cout<<"Attenzione il size di V è diverso da N"<<endl;
		}
	}
	
	void DFS(ofstream& out)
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
	
		if(!out)
		{
			cerr<<"Errore ofstream"<<endl;
			exit(1);
		}
		
		for(Node<T>* u : V)
		{
			out<<"Nodo: "<<u->val<<", d: "<<u->d<<", f: "<<u->f<<", Predecessore: ";
			if(u->pi != nullptr)
			{
				out<<u->pi->val<<endl;
			}
			else
				out<<"NIL"<<endl;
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
				v->pi = u;
				DFS_VISIT(v);
			}
		
		}
		time++;
		u->f = time;
		u->color = BLACK;
	
	
	
	}

};

int main()
{
	ifstream file("StressTest.txt");
	if(!file)
	{
		cerr<<"Errore apertura file"<<endl;
		exit(1);
	}
	
	Grafo<int> G;
	G.LoadFromFile(file);
	file.close();
	
	ofstream out("OUT.txt");
	G.DFS(out);



	return 0;
}





















