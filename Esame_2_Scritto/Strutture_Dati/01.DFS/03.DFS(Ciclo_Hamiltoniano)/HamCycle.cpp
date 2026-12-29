#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

const int WHITE = 0;
const int GRAY = 1;
const int BLACK = 2;
const int INF = 999999;

//Classe Nodo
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
			cout<<"Il size di V è diverso da N!"<<endl;
		}
	
	
	}
	
	vector<Node<T>*> HamCycle()
	{
		//Se V è vuoto non esiste alcun ciclo
		if(V.empty())
		{
			return {};
		}
		
		//dichiaro vettore visited
		vector<bool> visited(V.size(), false);
		
		//dichiaro vettore path
		vector<Node<T>*> path = {V[0]};
		
		visited[V[0]->id] = true;
		
		//Avvio il backtracking
		if(HamCycleUtil(V[0], V[0], visited, path))
		{
			//aggiungo il nodo iniziale alla fine
			path.push_back(V[0]);
			return path;
		}
		
		return {};
	
	
	}
	
	bool HamCycleUtil(Node<T>* u, Node<T>* start, vector<bool>& visited, vector<Node<T>*>& path)
	{
		//Caso base:
		//Se il size di path è uguale a V
		if(path.size() == V.size())
		{
			for(auto edge : Adj[u->id])
			{
				if(edge.first == start)
				{
					return true; //esiste l'arco tra il primo e l'ultimo nodo quindi il cicloesiste
				}
				
			}
			return false; //METTERLO FUORI DAL FOR IMPORTANTE!!
		}
		
		//Caso Ricorsivo
		for(auto edge : Adj[u->id])
		{
			Node<T>* v = edge.first;
			
			//Se v non è stato ancora visitato
			if(!visited[v->id])
			{
				//lo segno come visitato
				visited[v->id] = true;
				
				//lo aggiungo a path
				path.push_back(v);
				
				//continuo ricorsivamente se il percorso è buono propago true
				if(HamCycleUtil(v, start, visited, path))
				{
					return true;
				}
				else
				{
					visited[v->id] = false;
					path.pop_back();
				}
			
			}
		
		
		}
		return false;
	
	
	}


};

int main()
{
	ifstream file("Ham.txt");
	if(!file)
	{
		cerr<<"Errore file input"<<endl;
		exit(1);
	}
	
	Grafo<int> G;
	G.LoadFromFile(file);
	file.close();
	
	vector<Node<int>*> Ham;
	Ham = G.HamCycle();

	
	if(!Ham.empty())
	{
		for(Node<int>* u : Ham)
		cout<<"Nodo: "<<u->val<<" -> ";
	}
	
	


	return 0;
}





















