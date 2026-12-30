#include <iostream>
#include <fstream>
#include <vector>
#include <limits>

using namespace std;

template <typename T>
class MaxHeap
{

public:
	vector<T> A;
	int heapsize;
	bool isHeap;
	
	MaxHeap(vector<T>l) : A(l), heapsize(0), isHeap(false) {
		
		//BuildHeap();
	}
	
	//Metodi Parent, Left, Right
	int Parent(int i)
	{
		return (i-1)/2;
	}
	
	int Left(int i)
	{
		return 2*i+1;
	}
	
	int Right(int i)
	{
		return 2*i+2;
	}
	
	//Metodo Swap
	void Swap(T& a, T& b)
	{
		T tmp = a;
		a = b;
		b = tmp;
	}
	
	//Heapify
	void Heapify(int i)
	{
		int l = Left(i);
		int r = Right(i);
		int max = i;
		
		if(l < heapsize && A[l] > A[max])
		{
			max = l;
		}
		
		if(r < heapsize && A[r] > A[max])
		{
			max = r;
		}
		
		if(max != i)
		{
			Swap(A[i], A[max]);
			Heapify(max);
		}
	
	}
	
	void BuildHeap()
	{
		heapsize = A.size();
		
		for(int i = heapsize/2-1; i>= 0; i--)
		{
			Heapify(i);
		}
		isHeap = true;
	}
	
	void LoadFromFile(ifstream& in)
	{
		T x;
		
		while(in >> x)
		{
			A.push_back(x);
		}
	
	}
	
	void OutToFile(ofstream& out)
	{
		for(T x : A)
		{
			out<<x<<" ";
		}
		out<<endl;
	}
	
	void Increase_key(int i, T key)
	{
		if(!isHeap) BuildHeap();
	
		if(i<0 || i>=heapsize || key < A[i])
		{
			cerr<<"Errore increasekey"<<endl;
			exit(1);
		}
		
		A[i] = key;
		
		while(i>0 && A[i] > A[Parent(i)])
		{
			Swap(A[i], A[Parent(i)]);
			i = Parent(i);
		}
	
	}
	
	void Print()
	{
		for(T x : A)
		{
			cout<<x<<" ";
		}
		cout<<endl;
	
	}
	
	void HeapSort()
	{
		if(!isHeap) BuildHeap();
		
		for(int i = A.size()-1; i>0; i--)
		{
			Swap(A[0], A[i]);
			heapsize--;
			Heapify(0);
		
		}
		
		heapsize = A.size();
		isHeap = false;
	}
	
	
	//Altri Metodi
	
	T maximum()
	{
		if(!isHeap) BuildHeap();
		if(heapsize < 1)
		{
			cerr<<"Errore maximum"<<endl;
			exit(1);
		}
		
		return A[0];
		
	
	}
	
	T ExtractMax()
	{
		if(!isHeap) BuildHeap();
		
		if(heapsize < 1)
		{
			cerr<<"Errore ExtractMax"<<endl;
			exit(1);
		}
		
		T max = A[0];
		Swap(A[0], A[heapsize-1]);
		heapsize--;
		A.pop_back();
		Heapify(0);
		
		return max;
	}
	
	// Inserisce un nuovo elemento richiamando Increase_key (stile Cormen)
	void Insert(T key)
	{
   		 if(!isHeap) BuildHeap();                          // Se l'array non è ancora uno heap, lo costruisce prima

    		heapsize++;                                       // Incrementa la dimensione logica dello heap
    		A.push_back(numeric_limits<T>::lowest());         // Inserisce -INF come sentinella (così key >= A[i] è sempre vero)

    		Increase_key(heapsize - 1, key);                  // Imposta key nell'ultima posizione e lo fa risalire
	}

};

int main()
{
	ifstream file("Heap.txt");
	if(!file)
	{
		cerr<<"Errore file input"<<endl;
		exit(1);
		
	}
	
	vector<int> A;
	
	MaxHeap<int> M(A);
	
	M.LoadFromFile(file);
	file.close();
	
	M.Increase_key(53,130);
	M.Print();
	


	return 0;
}




















