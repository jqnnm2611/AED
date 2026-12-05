
#include <iostream>
#include <set>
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
struct CompareEntry
{
    bool operator()(const CEntry<T>& a, const CEntry<T>& b) const
    {
        if(a.y != b.y)
            return a.y < b.y;

        return a.x < b.x;
    }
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
    std::set<CEntry<T>, CompareEntry<T>> data;
    int nrows, ncols;
};

template <class T>
CSparseMatrix<T>::CSparseMatrix(int r, int c)
{
    nrows = r;
    ncols = c;
}

template <class T>
void CSparseMatrix<T>::set(int x, int y, T v)
{
    if(x < 0 || x >= ncols || y < 0 || y >= nrows)
        return;

    typename std::set<CEntry<T>, CompareEntry<T>>::iterator it;

    it = data.find(CEntry<T>(x, y, T()));

    if(it != data.end())
    {
        data.erase(it);

        if(v != T())
            data.insert(CEntry<T>(x, y, v));
    }
    else
    {
        if(v != T())
            data.insert(CEntry<T>(x, y, v));
    }
}

template <class T>
T CSparseMatrix<T>::get(int x, int y)
{
    if(x < 0 || x >= ncols || y < 0 || y >= nrows)
        return T();

    typename std::set<CEntry<T>, CompareEntry<T>>::iterator it;

    it = data.find(CEntry<T>(x, y, T()));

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
