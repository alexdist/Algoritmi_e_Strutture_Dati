#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

//classe Nodo in ABR: chiave-valore
template <typename T, typename S>
class Node{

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
class ABR{

public:
	Node<T,S>* root;
	
	ABR() : root(nullptr) {}
	
	void Insert(T k, S v)
	{
		Node<T,S>* z = new Node<T,S>(k, v);
		Node<T,S>* y = nullptr;
		Node<T,S>* x = root;
		
		while(x != nullptr)	//trovo la prima posizione NIL valida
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
	
	void PreOrder(Node<T,S>* x, vector<pair<T, S>>& res)
	{
		if(x != nullptr)
		{
			res.push_back({x->key, x->val});
			PreOrder(x->left, res);
			PreOrder(x->right, res);
		
		}
	
	
	}
	
	void InOrder(Node<T,S>* x, vector<pair<T, S>>& res)
	{
		if(x != nullptr)
		{
			
			PreOrder(x->left, res);
			res.push_back({x->key, x->val});
			PreOrder(x->right, res);
		
		}
	
	
	}
	
	void LoadFromFile(ifstream& in)
	{
		if(!in)
		{
			cerr<<"Errore"<<endl;
			exit(1);
		}
		T key;
		S val;
		
		while(in >> key >> val)
		{
			Insert(key, val);
		}
	
	}
	
	void PreOrderToFile(Node<T,S>*x, ofstream& out)
	{
		if(x != nullptr && out)
		{
			out<<"Chiave: "<<x->key<<", Valore: "<<x->val<<endl;
			PreOrderToFile(x->left, out);
			PreOrderToFile(x->right, out);
		}
	}

	// 15. Check-ABR(T): verifica se l'albero rispetta la proprietà di ordinamento ABR - Complessità: Theta(n)
    bool checkABR() {
        vector<T> v;                             // Crea un vettore vuoto per salvare le chiavi
        inorderToVector(root, v);                // Riempie il vettore con la visita Inorder
        for (int i = 0; i < static_cast<int>(v.size()) - 1; i++) { // Confronta ogni coppia consecutiva
            if (v[i] >= v[i + 1])                // Se un elemento non è strettamente minore del successivo...
                return false;                    // ...l'ordinamento è violato: non è un ABR
        }
        return true;                             // Tutti gli elementi sono ordinati: è un ABR valido
    }

 // --- ALTEZZA ---
    int height(Node<T>* x) {
        if (x == nullptr) return 0;                         // Caso base: nodo NIL ha altezza 0
        return 1 + max(height(x->left), height(x->right));  // 1 + altezza massima tra i due figli
    }

   // --- RICERCA (iterativa, 6 righe) ---
    Node<T>* search(T k) {
        Node<T>* x = root;                   // Parte dalla radice
        while (x != nullptr && k != x->key) {
            if (k < x->key) x = x->left;     // Se k è minore, scende a sinistra
            else x = x->right;               // Altrimenti scende a destra
        }
        return x;                            // Ritorna il nodo trovato o nullptr
    }

    // --- MINIMO E MASSIMO ---
    Node<T>* minimum(Node<T>* x) {
        while (x != nullptr && x->left != nullptr) x = x->left;   // Scende tutto a sinistra
        return x;
    }

    Node<T>* maximum(Node<T>* x) {
        while (x != nullptr && x->right != nullptr) x = x->right; // Scende tutto a destra
        return x;
    }

    // --- SUCCESSORE E PREDECESSORE (simmetrici) ---
    Node<T>* successor(Node<T>* x) {
        if (x->right != nullptr) return minimum(x->right); // Caso 1: minimo del sottoalbero destro
        Node<T>* y = x->p;                                 // Caso 2: primo antenato di cui x è a sinistra
        while (y != nullptr && x == y->right) {
            x = y;
            y = y->p;
        }
        return y;
    }

    Node<T>* predecessor(Node<T>* x) {
        if (x->left != nullptr) return maximum(x->left);   // Caso 1: massimo del sottoalbero sinistro
        Node<T>* y = x->p;                                 // Caso 2: primo antenato di cui x è a destra
        while (y != nullptr && x == y->left) {
            x = y;
            y = y->p;
        }
        return y;
    }

// --- TRAPIANTO E CANCELLAZIONE ---
    void transplant(Node<T>* u, Node<T>* v) {
        if (u->p == nullptr) 
        root = v;               // Se u era radice, v diventa radice
        else if (u == u->p->left) 
        u->p->left = v;    // Se u era figlio sx, aggiorna sx del padre
        else u->p->right = v;                        // Se u era figlio dx, aggiorna dx del padre
        
        if (v != nullptr) v->p = u->p;               // Aggiorna il padre di v
    }

    void remove(T k) {
        Node<T>* z = search(k);              // Cerca il nodo da eliminare
        if (z == nullptr) return;            // Se non c'è, esce

        if (z->left == nullptr) 
        transplant(z, z->right);      	 // Caso 1: manca figlio sx
        else if (z->right == nullptr) 
        transplant(z, z->left);  	// Caso 2: manca figlio dx
        else {                                                 // Caso 3: ha entrambi i figli
            Node<T>* y = minimum(z->right);                    // Trova il successore y
            if (y->p != z) {                                   // Caso 3.1: y non è figlio diretto di z
                transplant(y, y->right);
                y->right = z->right;
                y->right->p = y;
            }
            transplant(z, y);                                  // Caso 3.2: sostituisce z con y
            y->left = z->left;
            y->left->p = y;
        }
        delete z;                            // Libera la memoria
    }
    
     // 3a. Stampa della visita Preorder su FILE (18 pt)
    void print(ofstream& out) {                         // Riceve lo stream del file di output già aperto
        vector<pair<T, S>> res;                         // Crea un vettore vuoto per raccogliere i nodi in preorder
        pre(root, res);                                 // Popola il vettore res partendo dalla radice
        for (auto item : res) {                         // Scorre ogni coppia salvata nel vettore
            out << "chiave: " << item.first << ", valore: " << item.second << endl; // Scrive sul file
        }                                               // Fine ciclo for
    }                                                   // Fine metodo print

    // 3b. Stampa della visita Preorder a VIDEO (18 pt, alternativa al file)
    void printVideo() {                                 // Stampa l'albero in preorder direttamente su console
        vector<pair<T, S>> res;                         // Crea il vettore d'appoggio
        pre(root, res);                                 // Riempie il vettore con la visita preorder
        for (auto item : res) {                         // Scorre tutte le coppie
            cout << "chiave: " << item.first << ", valore: " << item.second << endl; // Stampa a video
        }                                               // Fine ciclo for
    }              
    
    // ========================================================================
    // PARTE 2: ESERCIZI EXTRA (6 + 6 PUNTI: Codifica, Decodifica, Ricerca)
    // ========================================================================

    // Supporto ricorsivo con backtracking per trovare il codice di un carattere
    bool findCode(Node<T, S>* x, string& bits, S target) { // Cerca target da x accumulando '0'/'1' in bits
        if (x == nullptr) return false;                 // Se il ramo è vuoto, il carattere non è qui

        if (x->left == nullptr && x->right == nullptr && x->val != '*') { // Se è una foglia valida (non '*')
            return (x->val == target);                  // Ritorna true se contiene il carattere cercato
        }                                               // Fine controllo foglia

        if (x->left != nullptr) {                       // Se esiste un figlio sinistro...
            bits.push_back('0');                        // ...aggiunge '0' al percorso corrente
            if (findCode(x->left, bits, target)) return true; // ...se lo trova a sinistra, risale con successo
            bits.pop_back();                            // ...altrimenti rimuove '0' (backtracking)
        }                                               // Fine ramo sinistro

        if (x->right != nullptr) {                      // Se esiste un figlio destro...
            bits.push_back('1');                        // ...aggiunge '1' al percorso corrente
            if (findCode(x->right, bits, target)) return true; // ...se lo trova a destra, risale con successo
            bits.pop_back();                            // ...altrimenti rimuove '1' (backtracking)
        }                                               // Fine ramo destro

        return false;                                   // Carattere non trovato in questo sottoalbero
    }                                                   // Fine metodo findCode

    // Esercizio 1 (6 pt): Codifica di Huffman
    string encode(const string& text) {                 // Converte una stringa di testo in stringa binaria [0,1]
        string bits = "";                               // Inizializza la stringa binaria risultante vuota
        for (char c : text) {                           // Cicla su ogni carattere c della stringa in input
            if (!findCode(root, bits, c)) return "";    // Accoda i bit di c; se c non esiste ritorna vuoto
        }                                               // Fine ciclo sui caratteri
        return bits;                                    // Restituisce l'intera sequenza binaria codificata
    }                                                   // Fine metodo encode

    // Esercizio 2 (6 pt): Decodifica di Huffman
    string decode(const string& bits) {                 // Converte una stringa binaria [0,1] nel testo originale
        string text = "";                               // Inizializza la stringa decodificata vuota
        Node<T, S>* x = root;                           // Parte dalla radice dell'albero

        for (char bit : bits) {                         // Legge un bit alla volta dalla stringa binaria
            if (bit == '0') x = x->left;                // Se il bit è '0', scende sul figlio sinistro
            else if (bit == '1') x = x->right;          // Se il bit è '1', scende sul figlio destro

            if (x != nullptr && x->left == nullptr && x->right == nullptr && x->val != '*') { // Foglia raggiunta
                text += x->val;                         // Aggiunge il carattere della foglia al testo
                x = root;                               // Torna alla radice per decodificare il prossimo simbolo
            }                                           // Fine controllo foglia
        }                                               // Fine ciclo sui bit
        return text;                                    // Restituisce il messaggio decodificato
    }                                  
};
