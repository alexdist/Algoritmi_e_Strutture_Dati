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
	
	Grafo() : V(), E(), Adj(), time(0) {}


	void AddNode(Node<T>* u)
	{
		u->id = V.size();
		V.push_back(u);
		Adj.resize(V.size());
	
	}
	
	Node<T>* GetOrCreateNode(T val)
	{
		//se il nodo esiste già lo restituisco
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
			AddEdge(nodeu,nodev, w, true);
		
		}
		
		if(V.size() != N)
		{
			cout<<"Il size di V è diverso da N!!"<<endl;
		}
	
	}
	
	vector<vector<Node<T>*>> SCC()
	{
		//Creo lo stack
		stack<Node<T>*> L;
		
		//inizializzo i nodi
		for(Node<T>* u : V)
		{
			u->color = WHITE;
			u->pi = nullptr;
		}
		time = 0;
		
		//Prima DFS
		for(Node<T>* u : V)
		{
			if(u->color == WHITE)
				DFS_VISIT(u,L);
				
		}
		
		//Creo GT e imposto il timer
		Grafo<T> GT = CreateGT();
		GT.time = 0;
		
		//creo il vettore che conterrà le SCC trovate
		vector<vector<Node<T>*>> sccList;
		
		//Finchè lo stack non è vuoto
		while(!L.empty())
		{
			//Estraggo il nodo in testa
			Node<T>* v = L.top();
			L.pop();
			
			//cerco lo stesso nodo in GT
			Node<T>* vT = GT.V[v->id];
			
			//Se il colore è bianco significa che non appartiene a nessuna SCC
			if(vT->color == WHITE)
			{
				//creo il vettore che conterrà la scc attuale
				vector<Node<T>*> comp;
				
				//Avvio la seconda visita DFS
				DFS_VISIT2(vT, GT, comp);
				
				//Aggiungo la scc alla sccList
				sccList.push_back(comp);
			
			}
		}
		//restituisco le SCC trovate
		return sccList;
	
	}
	
	Grafo<T> CreateGT()
	{
		Grafo<T> GT;
		
		//Inserisco in GT tutti i nodi del grafo originale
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
				DFS_VISIT(v, L);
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
		comp.push_back(V[u->id]);
		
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
	
	void Print(const vector<vector<Node<T>*>>& sccList)
	{
		for(size_t i = 0; i<sccList.size(); i++)
		{
			cout<<"SCC [ "<<i+1<<" ]: ";
			
			for(Node<T>* u : sccList[i])
			{
				cout<<u->val<<" ";
			}
			cout<<endl;
		}
	
	}
	
	

};


int main()
{
	ifstream file("GrafoC.txt");
	if(!file)
	{
		cerr<<"Errore file input"<<endl;
		exit(1);
	}
	
	Grafo<char> G;
	
	G.LoadFromFile(file);
	file.close();
	
	vector<vector<Node<char>*>> SCC;
	
	SCC = G.SCC();
	
	G.Print(SCC);
	
	return 0;



}


























