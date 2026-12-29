#include <iostream>
#include <fstream>
#include <stack>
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
		//Se il nodo esiste già lo restituisce
		for(Node<T>* u : V)
		{
			if(u->val == val)
				return u;
		}
		
		//altrimenti lo crea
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
			
			AddEdge(nodeu, nodev, w, true);	
			
		}
		
		if(V.size() != N)
		{
			cout<<"Il size di V: "<<V.size()<<" è diverso da N: "<<N<<endl;
		}
	
	}
	
	void TopologicalOrder(ofstream& out)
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
			{
				DFS_VISIT(u,L);
			}
		}
		
		vector<Node<T>*> order;
		while(!L.empty()){
			
			order.push_back(L.top());
			L.pop();
		
		}
		
		if(!out)
		{
			cerr<<"Errore ofstream"<<endl;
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
				DFS_VISIT(v,L);
			}
			
			else if(v->color == GRAY)
			{
				cout<<"Il Grafo non è un DAG!"<<endl;
				exit(1);
			}
			
		}
		
		time++;
		u->f = time;
		u->color = BLACK;
		L.push(u);
	
	
	}

};


int main()
{
	ifstream file("GRP.txt");
	if(!file)
	{
		cerr<<"Errore lettura file"<<endl;
		exit(1);
	}
	
	Grafo<char> G;
	
	G.LoadFromFile(file);
	file.close();
	
	ofstream out("OUT.txt");
	
	G.TopologicalOrder(out);

	



	return 0;
}














