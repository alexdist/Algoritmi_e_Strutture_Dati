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
	
	//Comparatore per trasformare la priority_queue in un MinHeap basato su d
	struct CompareNode{
		bool operator()(const Node<T>* a, const Node<T>* b) const
		{
			return a->d > b->d;
		}
	};
	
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
	
	
	void Prim(Node<T>* s)
	{
		for(Node<T>* u : V)
		{
			u->d = INF; //Chiave minima iniziale
			u->pi = nullptr;
		}
		
		vector<bool> inMST(V.size(), false); //Nodi già nell'MST
		priority_queue<Node<T>*, vector<Node<T>*>, CompareNode> Q; //MinHeap su d
		
		s->d = 0; //Costo radice 0
		Q.push(s);	//Avvio sorgente
		
		while(!Q.empty())
		{
			Node<T>* u = Q.top(); //estrae nodo con chiave minima
			Q.pop();
			
			if(inMST[u->id]) continue; //Ignora copie duplicate in cosa
			inMST[u->id] = true;	//Aggiunge u all'MST
			
			for(auto edge : Adj[u->id])
			{
				Node<T>* v = edge.first;
				int w = edge.second;
				
				//Se v non è nell'MST e l'arco migliora la chiave
				if(!inMST[v->id] && w < v->d)
				{
					v->d = w; //aggiorna peso minimo
					v->pi = u;	//imposta padre
					Q.push(v);	//Reinserisce con nuova priorità
				}
			}
		
		}
	
	}
	
	void PrintMST()
	{
		int pesoTot = 0;
		
		cout<<"Archi dell'MST:"<<endl;
		for(Node<T>* u : V)
		{
			//Salta la radice (che ha pi = nullptr) e i nodi eventualmente disconnessi (d == INF)
			if(u->pi != nullptr)
			{
				cout<<u->pi->val <<" - "<<u->val<<" : "<<u->d <<endl;
				pesoTot += u->d;
			}
		}
		
		cout<<"Peso tot MST: "<<pesoTot<<endl;
	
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
	
	Grafo<int> G;
	G.LoadFromFile(file);
	file.close();
	
	G.BFS(G.V[0]);
	
	G.Prim(G.V[0]);
	G.PrintMST();
	
	


}
