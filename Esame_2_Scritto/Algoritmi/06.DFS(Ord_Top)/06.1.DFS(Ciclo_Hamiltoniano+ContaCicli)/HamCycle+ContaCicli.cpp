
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

//Classe Grafo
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
	
	
	vector<Node<T>*> TopOrd()
	{
		stack<Node<T>*> L;
		
	
		for(Node<T>* u : V)
		{
			u->color = WHITE;
			u->d = 0;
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
		u->d = time;
		u->color = GRAY;
		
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
		u->f = time;
		u->color = BLACK;
		L.push(u);
	
	
	}
	
	
	//Ciclo Hamiltoniano
	
	vector<Node<T>*> HamCycle()
	{
	
		//Se il vettore V è vuoto non esiste alcun ciclo
		if(V.empty())
		{
			return {};
		}
		
		//dichiaro vettore visited
		vector<bool> visited(V.size(), false);
		
		//dichiaro vettore path
		vector<Node<T>*> path = {V[0]};
		
		visited[V[0]->id] = true;
		
		//Avvio Backtracking
		if(HamCycleUtil(V[0], V[0], visited, path))
		{
			//Aggiungo il primo nodo alla fine e restituisco il ciclo
			path.push_back(V[0]);
			return path;
		}
		else
			return {};
	}
	
	bool HamCycleUtil(Node<T>* u, Node<T>* start, vector<bool>& visited, vector<Node<T>*>& path)
	{
		//Caso Base path size è uguale a v size
		if(path.size() == V.size())
		{
			for(auto edge : Adj[u->id])
			{
				if(edge.first == start)
				{
					return true;	//ciclo completo
				}
				else
					return false;
			}
		
		}
		
		//Caso Ricorsivo
		for(auto edge : Adj[u->id])
		{
			Node<T>* v = edge.first;
			
			//Se v non è stato visitato
			if(!visited[v->id])
			{
				//lo segno come visitato
				visited[v->id] = true;
				
				//lo aggiungo al path
				path.push_back(v);
				
				//continuo ricorsivamente e propago true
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
	
	
	//Conta Cicli
		int CicleCount()
	{
		int ciclecount = 0;
	
		for(Node<T>* u : V)
		{
			u->color = WHITE;
			u->d = INF;
			u->f = 0;
			u->pi = nullptr;
		}
		time = 0;
		
		for(Node<T>* u : V)
		{
			if(u->color == WHITE)
			{
				DFS_VISITCC(u, ciclecount);
			}
		}
		
		return ciclecount;
	
	
	}
	
	void DFS_VISITCC(Node<T>* u, int& ciclecount)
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
				DFS_VISITCC(v, ciclecount);
			}
			else if(v->color == GRAY)
			{
				ciclecount++;
			}
		}
		time++;
		u->f = time;
		u->color = BLACK;
	}
	
	
};


int main()
{
	
	ifstream file("Ham.txt");
	if(!file)
	{
		cerr<<"Errore file input Ham.txt"<<endl;
		exit(1);
	}

	Grafo<int> G;
	
	G.LoadFromFile(file);
	file.close();
	
	vector<Node<int>*> toporder;
	
	toporder = G.TopOrd();
	
	for(Node<int>* u : toporder)
	{
		cout<<"Nodo: "<<u->val<<", d: "<<u->d<<", f: "<<u->f<<", Predecessore: ";
		if(u->pi != nullptr)
		{
			cout<<u->pi->val<<endl;
			
		}
		else
			cout<<"NIL"<<endl;
	
	}
	
	vector<Node<int>*> hamcycle;
	
	hamcycle = G.HamCycle();
	
	if(hamcycle.empty())
	{
		cout<<"Nessun ciclo hamiltoniano trovato."<<endl;
	}
	else
	{
		cout<<endl<<"CICLO HAMILTONIANO: "<<endl;
		for(Node<int>* u : hamcycle)
		{
			cout<<u->val<<" -> ";
			
	
		}
	}	
	
	int ncicli = G.CicleCount();
	cout<<endl<<"Numero cicli: "<<ncicli<<endl;
	
	
	



	return 0;
}


















