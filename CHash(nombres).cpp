
#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <deque>
using namespace std;

// Funcion hash para nombres
struct hashString
{
    unsigned int operator()(const string& nombre)
    {
        unsigned int h = 0;

        for(int i = 0; i < nombre.size(); i++)
            h = h * 31 + nombre[i];

        return h;
    }
};

// Tabla Hash generica
template<class T, class S, class F, int Z>
class CHashTable
{
public:
    CHashTable();
    ~CHashTable();

    void ins(const T& v);
    bool find(const T& v);
    bool rem(const T& v);
    void print();
    void countCollisions();

private:
    S* table;
    F hash;
    int collisions[Z];
};

template<class T, class S, class F, int Z>
CHashTable<T,S,F,Z>::CHashTable()
{
    table = new S[Z];
}

template<class T, class S, class F, int Z>
CHashTable<T,S,F,Z>::~CHashTable()
{
    delete[] table;
}

template<class T, class S, class F, int Z>
void CHashTable<T,S,F,Z>::ins(const T& v)
{
    int pos = hash(v) % Z;
    table[pos].push_back(v);
}

template<class T, class S, class F, int Z>
bool CHashTable<T,S,F,Z>::find(const T& v)
{
    int pos = hash(v) % Z;

    for(typename S::iterator it = table[pos].begin();
        it != table[pos].end(); it++)
    {
        if(*it == v) return true;
    }

    return false;
}

template<class T, class S, class F, int Z>
bool CHashTable<T,S,F,Z>::rem(const T& v)
{
    int pos = hash(v) % Z;

    for(typename S::iterator it = table[pos].begin();
        it != table[pos].end(); it++)
    {
        if(*it == v)
        {
            table[pos].erase(it);
            return true;
        }
    }

    return false;
}

template<class T, class S, class F, int Z>
void CHashTable<T,S,F,Z>::print()
{
    for(int i = 0; i < Z; i++)
    {
        cout << i << ": ";

        for(typename S::iterator it = table[i].begin();
            it != table[i].end(); it++)
        {
            cout << *it << " -> ";
        }

        cout << "NULL" << endl;
    }
}

template<class T, class S, class F, int Z>
void CHashTable<T,S,F,Z>::countCollisions()
{
    for(int i = 0; i < Z; i++)
    {
        if(table[i].size() > 1)
            collisions[i] = table[i].size() - 1;
        else
            collisions[i] = 0;
    }
}

int main()
{
    CHashTable<string, vector<string>, hashString, 7> h;

    h.ins("ANA");
    h.ins("JOSE");
    h.ins("MARIA");
    h.ins("PEDRO");
    h.ins("NAA");

    cout << "Tabla Hash:" << endl;
    h.print();

    cout << "\nBuscando ANA: " << h.find("ANA") << endl;
    cout << "Buscando LUIS: " << h.find("LUIS") << endl;

    cout << "\nEliminando JOSE: " << h.rem("JOSE") << endl;

    cout << "\nTabla despues de eliminar:" << endl;
    h.print();

    return 0;
}
