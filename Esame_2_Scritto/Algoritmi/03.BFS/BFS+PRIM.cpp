#include <iostream>
#include <fstream>
#include <vector>
#include <queue>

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
	
	Grafo() : V{}, E{}, Adj{}, time(0) {}

	
	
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
			
			AddEdge(V[u], V[v], w, false);
		
		}
	
	}
	
	void BFS(Node<T>* s, ofstream& out)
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
					v->d = u->d+1;
					Q.push(v);
				}
			}
			
			u->color = BLACK;
		
		}
		
		if(!out)
		{
			cerr<<"Errore scrittura su File BFS"<<endl;
			exit(1);
		}
		
		for(Node<T>* u : V)
		{
			out<<"Nodo: "<<u->val<<", Distanza da S: "<<u->d<<", Predecessore: ";
			if(u->pi != nullptr)
			{
				out<<u->pi->val<<endl;
			}
			else
				out<<"NIL"<<endl;
		
		}
	
	
	}
	
	
	vector<Node<T>*> Prim(Node<T>* r)
	{
		//Inizializzazione Nodi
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
		
		//Coda di Priorità
		for(size_t i = 0; i<V.size(); i++)
		{
			Node<T>* u = nullptr;
			int minKey = INF;
			
			for(Node<T>* node : V)
			{
				if(node->color == WHITE && node->d < minKey)
				{
					u = node;
					minKey = node->d;				
				
				}
			
			}
			
			if(u == nullptr)
				break;
				
			u->color = BLACK;
			
			for(auto edge : Adj[u->id])
			{
				Node<T>* v = edge.first;
				int w = edge.second;
				
				if(v->color == WHITE && w < v->d)
				{
					v->pi = u;
					v->d = w;
				}
			
			}
		}
		return V;
	}
	
	void Print_MST(vector<Node<T>*> MST)
	{
		int totw = 0;
		
		for(Node<T>* u : MST)
		{
			if(u->pi != nullptr)
				{	
					cout<<"("<<u->pi->val<<", "<<u->val<<")"<<endl;
					totw += u->d;
				}
		}
		cout<<"Peso MST: "<<totw<<endl;
	
	
	}
	
	bool IsBinary(const vector<Node<T>*>& M)
	{
		if(M.empty())
			return true;
		
		//conta quanti figli ha ciascun nodo nell'MST (usando u->id come indice)
		vector<int> childrenCount(V.size(), 0);
		
		for(Node<T>* u : M)
		{
			if(u != nullptr && u->pi != nullptr)
			{
				childrenCount[u->pi->id]++;
				
				//Se un nodo ha più di 2 figli, l'albero non è binario
				if(childrenCount[u->pi->id] > 2)
					return false;
				
			}
		
		}
		
		return true;
	
	}

};

int main()
{
	ifstream file("GRP2.txt");
	if(!file)
	{
		cerr<<"Errore lettura file GRP"<<endl;
		exit(1);
	}
	
	Grafo<int> G;
	G.LoadFromFile(file);
	file.close();
	
	ofstream out("OUT.txt");
	
	G.BFS(G.V[0], out);
	
	vector<Node<int>*> MST = G.Prim(G.V[0]);
	G.Print_MST(MST);
	
	if(G.IsBinary(MST))
	{
		cout<<"L'albero è binario"<<endl;
	}
	else
		cout<<"L'albero non è binario"<<endl;
	
	

	return 0;
}


























