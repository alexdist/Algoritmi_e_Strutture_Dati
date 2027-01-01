#include <iostream>
#include <fstream>
#include <vector>
#include <queue>

using namespace std;

const int WHITE = 0;
const int GRAY = 1;
const int BLACK = 2;
const int INF = 999999;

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

template <typename T>
class Edge
{

public:
	Node<T>* u;
	Node<T>* v;
	int w;
	
	Edge(Node<T>* src, Node<T>* dst, int weight = 1) : u(src), v(dst), w(weight) {}

};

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
			if(u->val == val)
				return u;
		
		//Altrimenti lo creo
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
		
		for(size_t i = 0; i<N; i++)
		{
			AddNode(new Node<T>(i));
		}
		
		for(size_t i = 0; i<M; i++)
		{
			T u,v;
			int w;
			in >> u >> v >> w;
			
			
			AddEdge(V[u],V[v], w, true);
		
		}
		
		if(V.size() != N)
		{
			cout<<"size di V diverso da N!"<<endl;
		}
	
	}
	
	
	void Initialize_Single_Source(Node<T>* s)
{
	for(Node<T>* u : V)
	{
		u->d = INF;
		u->pi = nullptr;
	}
	
	s->d = 0;
	s->pi = nullptr;
}

bool Relax(Node<T>* u, Node<T>* v, int w)
{
	if(u->d != INF && v->d > w + u->d)
	{
		v->d = w+u->d;
		v->pi = u;
		return true;
	}
	return false;

}

void Dijkstra(Node<T>* s)
{
	Initialize_Single_Source(s);
	
	vector<bool> visited(V.size(), false);
	
	priority_queue<Node<T>*, vector<Node<T>*>, CompareNode> Q;
	
	Q.push(s);
	
	while(!Q.empty())
	{
		Node<T>* u = Q.top();
		Q.pop();
		
		if(visited[u->id]) continue;
		visited[u->id] = true;

		
		for(auto edge : Adj[u->id])
		{
			Node<T>* v = edge.first;
			int w = edge.second;
			
			if(!visited[v->id] && Relax(u,v,w))
			{
				Q.push(v);
			}
		}
	}
}

void Print(Node<T>* s)
{
	cout<<"Cammini minimi da s "<<s->val<<":"<<endl;
	
	for(Node<T>* u : V)
	{
		cout<<"Nodo "<<u->val<<" -> d = ";
		if(u->d == INF)
			cout<<"INF";
		else
			cout<<u->d;
		
		if(u->pi != nullptr)
			cout<<" (padre: "<<u->pi->val<<")";
		cout<<endl;
	
	}

}

	
	
};


int main()
{
	
	ifstream file("GRP.txt");
	if(!file)
	{
		cerr<<"Errore file input"<<endl;
		exit(1);
	}

	Grafo<int> G;
	G.LoadFromFile(file);
	file.close();
	
	G.Dijkstra(G.V[0]);
	G.Print(G.V[0]);

	return 0;
}
















