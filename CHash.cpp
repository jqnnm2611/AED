#include <iostream>
#include <assert.h>
using namespace std;

struct CNode
{
    CNode(int v)
    {
        value = v;
        next = 0;
    }
    
    int value;
    CNode* next;
};

class CHash
{
public:
    CHash(int s);
    ~CHash();
    void ins(int v);
    bool find(int v);
    bool rem(int v);
    void print();

private:
    CNode** table;
    int size;

    int hash(int v);
};

CHash::CHash(int s)
{
    size = s;
    table = new CNode*[size];
    for(int i = 0; i < size; i++) table[i] = 0;
}

int CHash::hash(int v)
{
    return v % size;
}

void CHash::ins(int v)
{
    int pos = hash(v);
    CNode* aux = new CNode(v);
    aux->next = table[pos];
    table[pos] = aux;
}

bool CHash::find(int v)
{
    int pos = hash(v);
    for(CNode** p = &table[pos]; *p != 0; p = &((*p)->next))
        if((*p)->value == v) return true;
    return false;
}

bool CHash::rem(int v)
{
    int pos = hash(v);
    for(CNode** p = &table[pos]; *p != 0; p = &((*p)->next))
        if((*p)->value == v)
        {
            CNode* aux = *p;
            *p = aux->next;
            delete aux;
            return true;
        }
    return false;
}

CHash::~CHash()
{
    for(int i = 0; i < size; i++)
    {
        while(table[i] != 0)
        {
            CNode* aux = table[i];
            table[i] = table[i]->next;
            delete aux;
        }
    }
    delete[] table;
}

void CHash::print()
{
    for(int i = 0; i < size; i++)
    {
        cout << i << ": ";
        for(CNode** p = &table[i]; *p != 0; p = &((*p)->next))
        {
            cout << (*p)->value << " -> ";
        }
        cout << "NULL" << endl;
    }
}


int main()
{
    CHash h(7);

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
