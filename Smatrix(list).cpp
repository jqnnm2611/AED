
#include <iostream>
#include <list>
using namespace std;

template <class T>
struct CEntry
{
    CEntry(int a, int b, T v)
    {
        x = a;
        y = b;
        value = v;
    }

    int x, y;
    T value;
};

template <class T>
class CSparseMatrix
{
public:
    CSparseMatrix(int r, int c);
    void set(int x, int y, T v);
    T get(int x, int y);

    struct CX
    {
        CX(CSparseMatrix<T>* m, int a, int b);
        CX& operator=(T n);
        operator T();

        int x, y;
        CSparseMatrix<T>* pm;
    };

    CX operator()(int x, int y);

private:
    list<CEntry<T>> data;
    int nrows, ncols;

    typename list<CEntry<T>>::iterator find(int x, int y);
};

template <class T>
CSparseMatrix<T>::CSparseMatrix(int r, int c)
{
    nrows = r;
    ncols = c;
}

template <class T>
typename list<CEntry<T>>::iterator
CSparseMatrix<T>::find(int x, int y)
{
    typename list<CEntry<T>>::iterator it;

    for(it = data.begin(); it != data.end(); it++)
        if(it->x == x && it->y == y)
            return it;

    return data.end();
}

template <class T>
void CSparseMatrix<T>::set(int x, int y, T v)
{
    if(x < 0 || x >= ncols || y < 0 || y >= nrows)
        return;

    typename list<CEntry<T>>::iterator it = find(x, y);

    if(it != data.end())
    {
        if(v == T())
            data.erase(it);
        else
            it->value = v;
    }
    else
    {
        if(v != T())
            data.push_back(CEntry<T>(x, y, v));
    }
}

template <class T>
T CSparseMatrix<T>::get(int x, int y)
{
    if(x < 0 || x >= ncols || y < 0 || y >= nrows)
        return T();

    typename list<CEntry<T>>::iterator it = find(x, y);

    if(it != data.end())
        return it->value;

    return T();
}

template <class T>
CSparseMatrix<T>::CX::CX(CSparseMatrix<T>* m, int a, int b)
{
    pm = m;
    x = a;
    y = b;
}

template <class T>
typename CSparseMatrix<T>::CX&
CSparseMatrix<T>::CX::operator=(T n)
{
    pm->set(x, y, n);
    return *this;
}

template <class T>
CSparseMatrix<T>::CX::operator T()
{
    return pm->get(x, y);
}

template <class T>
typename CSparseMatrix<T>::CX
CSparseMatrix<T>::operator()(int x, int y)
{
    return CX(this, x, y);
}

int main()
{
    CSparseMatrix<int> m(3, 4);

    m.set(2, 0, 8);
    m.set(0, 2, 5);

    cout << m.get(2, 0) << endl;
    cout << m.get(1, 1) << endl;

    m(2, 0) = 20;
    cout << m(2, 0) << endl;

    m(0, 2) = 0;
    cout << m(0, 2) << endl;

    return 0;
}
