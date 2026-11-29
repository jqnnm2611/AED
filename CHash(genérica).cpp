
#include <iostream>
#include <assert.h>
#include <deque>
#include <vector>
#include <list>
using namespace std;

struct hashInt
{
    int operator()(int v)
    {
        return v % 7;
    }
};

template <class T>
struct CNode
{
    CNode(T v)
    {
        value = v;
        next = 0;
    }

    T value;
    CNode<T>* next;
};

template <class T, class H, class C>
class CHash
{
public:
    CHash(int s);
    ~CHash();

    void ins(T v);
    bool find(T v);
    bool rem(T v);
    void print();

private:
    C table;
    int size;
    H hash;
};

template <class T, class H, class C>
CHash<T,H,C>::CHash(int s)
{
    size = s;
    for(int i = 0; i < size; i++)
        table.push_back(0);
}

template <class T, class H, class C>
void CHash<T,H,C>::ins(T v)
{
    int pos = hash(v);

    typename C::iterator p = table.begin();

    for(int i = 0; i < pos; i++)
        p++;

    CNode<T>* aux = new CNode<T>(v);
    aux->next = *p;
    *p = aux;
}

template <class T, class H, class C>
bool CHash<T,H,C>::find(T v)
{
    int pos = hash(v);

    typename C::iterator p = table.begin();

    for(int i = 0; i < pos; i++)
        p++;

    for(CNode<T>* q = *p; q != 0; q = q->next)
        if(q->value == v) return true;

    return false;
}

template <class T, class H, class C>
bool CHash<T,H,C>::rem(T v)
{
    int pos = hash(v);

    typename C::iterator p = table.begin();

    for(int i = 0; i < pos; i++)
        p++;

    CNode<T>** q = &(*p);

    while(*q != 0)
    {
        if((*q)->value == v)
        {
            CNode<T>* aux = *q;
            *q = aux->next;
            delete aux;
            return true;
        }

        q = &((*q)->next);
    }

    return false;
}

template <class T, class H, class C>
CHash<T,H,C>::~CHash()
{
    typename C::iterator p = table.begin();

    while(p != table.end())
    {
        while(*p != 0)
        {
            CNode<T>* aux = *p;
            *p = (*p)->next;
            delete aux;
        }

        p++;
    }
}

template <class T, class H, class C>
void CHash<T,H,C>::print()
{
    int i = 0;

    for(typename C::iterator p = table.begin(); p != table.end(); p++)
    {
        cout << i++ << ": ";

        for(CNode<T>* q = *p; q != 0; q = q->next)
            cout << q->value << " -> ";

        cout << "NULL" << endl;
    }
}

int main()
{
    CHash<int, hashInt, list<CNode<int>*>> h(7);

    h.ins(10);
    h.ins(17);
    h.ins(24);
    h.ins(5);
    h.ins(12);
    h.ins(8);

    cout << "Tabla hash:" << endl;
    h.print();

    cout << "\nBuscando 17: " << h.find(17) << endl;
    cout << "Buscando 30: " << h.find(30) << endl;

    cout << "\nEliminando 17: " << h.rem(17) << endl;
    cout << "Eliminando 30: " << h.rem(30) << endl;

    cout << "\nTabla despues de eliminar:" << endl;
    h.print();

    return 0;
}
