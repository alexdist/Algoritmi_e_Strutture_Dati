#include <iostream>
#include <fstream>
#include <vector>
#include <limits>

using namespace std;

//classe MinHeap
template <typename T>
class MinHeap{

public:
	vector<T> A;
	int heapsize;
	bool isHeap;
	
	MinHeap(const vector<T>& v) : A(v), heapsize(A.size()), isHeap(false)
	{
		BuildMinHeap();
	}
	
	
	//Metodi Parent, Left, Right e Swap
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
	
	
	void Swap(T& a, T& b)
	{
		T tmp = a;
		a = b;
		b = tmp;
	}
	
	//Metodi MinHeapify, BuildMinHeap e HeapSort
	void MinHeapify(int i)
	{
		int l = Left(i);
		int r = Right(i);
		int min = i;
		
		if(l < heapsize && A[l] < A[min])
			min = l;
		if(r < heapsize && A[r] < A[min])
			min = r;
		if(min != i)
		{
			Swap(A[i], A[min]);
			MinHeapify(min);
		}
	}
	
	void BuildMinHeap()
	{
		heapsize = A.size();
		
		for(int i = heapsize/2-1; i>=0; i--)
		{
			MinHeapify(i);
		}
		
		isHeap = true;
	
	}
	
	void HeapSort()
	{
		if(!isHeap) BuildMinHeap();
		
		for(int i = A.size()-1; i>0; i--)
		{
			Swap(A[0], A[i]);
			heapsize--;
			MinHeapify(0);
		}
		heapsize = A.size();
		isHeap = false;
	
	}
	
	void DecreaseKey(int i, T key)
	{
		if(i<0 || i >= heapsize || key > A[i])
		{
			cerr<<"Errore Decrease ky"<<endl;
			exit(1);
		}
		
		A[i] = key;
		
		while(i > 0 && A[i] < A[Parent(i)])
		{
			Swap(A[i], A[Parent(i)]);
			i = Parent(i);
		
		}
	
	
	}
	
	
	void LoadFromFile(ifstream& in)
	{
	
		T x;
		
		while(in >> x)
		{
			A.push_back(x);
		}
		
		BuildMinHeap();
	
	}
	
	void PrintOut(ofstream& out)
	{
		for(int i = 0; i<heapsize; i++)
		{
			out<<A[i]<<" ";
		}
		out<<endl;
	
	}
	
	void PrintVideo()
	{
		for(int i = 0; i<heapsize; i++)
		{
			cout<<A[i]<<" ";
		}
		cout<<endl;
	
	}
	
};

int main()
{
	
	vector<int> V;
	MinHeap<int> M(V);
	
	ifstream file("Heap.txt");
	if(!file)
	{
		cerr<<"Errore file input"<<endl;
		exit(1);
	}
	
	cout<<"Carico gli elementi dal file nel vettore e costruisco il minheap"<<endl;
	M.LoadFromFile(file);
	
	ofstream out("OUT.txt");
	M.PrintOut(out);
	
	//M.DecreaseKey(53,30);
	//M.PrintVideo();
	
	M.HeapSort();
	M.PrintVideo();
	




	return 0;
}



















