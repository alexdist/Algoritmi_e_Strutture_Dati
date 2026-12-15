#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

//classe Nodo
template <typename T, typename S>
class Node
{

public:	
	T key;
	S val;
	Node<T,S>* p;
	Node<T,S>* left;
	Node<T,S>* right;
	
	Node(T k, S v) : key(k), val(v), p(nullptr), left(nullptr), right(nullptr) {}
	

};

//classe ABR
template <typename T, typename S>
class ABR
{

public:
	Node<T,S>* root;
	
	ABR() : root(nullptr){}
	
	
	
	void Insert(T k, S v)
	{
		Node<T,S>* z = new Node<T,S>(k,v);
		Node<T,S>* y = nullptr;
		Node<T,S>* x = root;
		
		while(x != nullptr)
		{
			y = x;		//in y salvo l'ultimo padre valido
			if(z->key < x->key)
				x = x->left;
			else
				x = x->right;
		}
		
		z->p = y;
		
		if(y == nullptr)
			root = z;
		else if(z->key < y->key)
			y->left = z;
		else
			y->right = z;
	
	
	}
	
	void PreOrder(Node<T,S>* x, vector<pair<T,S>>& res)
	{
		if(x != nullptr)
		{
		res.push_back({x->key, x->val});
		PreOrder(x->left, res);
		PreOrder(x->right, res);
		}
	}
	
	void LoadFromFile(ifstream& in)
	{
		T key;
		S val;
		
		while(in >> key >> val)
		{
			Insert(key, val);
		
		}
	
	}
	
	void OutToFile(ofstream& out)
	{
		vector<pair<T,S>> r;
		PreOrder(root, r);
		
		out<<"OUTPUT PREORDER"<<endl;
		for(auto p : r)
		{
			out<<"Chiave: "<<p.first<<"Valore: "<<p.second<<endl;
			
		}
		out<<endl;
	}
	
	//Codifica HuffMan
	string Encode(const string& text)
	{
		string bits= ""; //inizializza stringa binaria vuota
		
		
		for(char c : text)
		{
			if(!FindCode(root, bits, c))
				return "";
		}
		
		return bits;
	
	}
	
	bool FindCode(Node<T,S>* x, string& bits, S target)
	{
		if(x == nullptr)
			return false;
		if(x->left == nullptr && x->right == nullptr && x->val != '*')
			return (x->val == target);
		
		if(x->left != nullptr)
		{
			bits.push_back('0');
			if(FindCode(x->left, bits, target))
				return true;
			bits.pop_back();
		}
		
		if(x->right != nullptr)
		{
			bits.push_back('1');
			if(FindCode(x->right, bits,target))
				return true;
			bits.pop_back();
		}
		
		return false;
	
	}
	
	string Decode(const string& bits)
	{
		string text = "";
		Node<T,S>* x = root;
		
		for(char bit : bits)
		{
			if(bit == '0')
				x=x->left;
			else if(bit == '1')
				x = x->right;
				
			if(x != nullptr && x->left == nullptr && x->right == nullptr && x->val != '*')
			{
				text += x->val;
				x = root;
			}	
		}
		return text;
	
	}
	
};

int main()
{
	ifstream file("ABR.txt");
	if(!file)
	{
		cerr<<"Errore file input"<<endl;
		exit(1);
	}
	
	/*ABR<int,char> A;
	A.LoadFromFile(file);
	file.close();
	
	cout<<"OUTPUT PREORDER su file"<<endl;
	ofstream out("OUT.TXT");
	A.OutToFile(out);*/
	
	ABR<int, char> Ht;
	Ht.LoadFromFile(file);
	file.close();
	
	//codifica
	string testoOriginale = "BC";
	string stringaCodificata = Ht.Encode(testoOriginale);
	
	if(stringaCodificata.empty())
	{
		cout<<"Errore nella codifica"<<endl;
	}
	
	
	cout<<"Testo originale: "<<testoOriginale<<endl;
	cout<<"Stringa codificata: "<<stringaCodificata<<endl;
	
	//Decodifica
	string stringaDecodificata = Ht.Decode(stringaCodificata);
	cout<<"Stringa decodificata: "<< stringaDecodificata<<endl;
	
	
	return 0;
}
