
#include <iostream>
#include <list>
#include <vector>
#include <deque>
using namespace std;

struct hashInt
{
    int operator()(int v)
    {
        return v;
    }
};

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

private:
    S* table;
    F hash;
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

int main()
{
    CHashTable<int, vector<int>, hashInt, 7> h;

    h.ins(10);
    h.ins(17);
    h.ins(24);
    h.ins(5);
    h.ins(12);
    h.ins(8);

    h.print();

    return 0;
}
