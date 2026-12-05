
#include <iostream>
#include <vector>
#include <assert.h>
using namespace std;

struct mayor
{
    template <class T>
    bool operator()(const T& a, const T& b) {
        return a > b;
    }
};

struct menor
{
    template <class T>
    bool operator()(const T& a, const T& b) {
        return a < b;
    }
};

template <class T, class Ord>
class CHeap
{
    public:
        void push(T x);
        void pop();
        T& top();
        bool empty();
        int size();

    private:
        vector<T> arr;
};

template <class T, class Ord>
void CHeap<T, Ord>::push(T x)
{
    arr.push_back(x);

    int i = arr.size() - 1;
    int p = (i - 1) / 2;

    Ord fun;

    while(i > 0 && fun(arr[i], arr[p]))
    {
        T temp = arr[i];
        arr[i] = arr[p];
        arr[p] = temp;

        i = p;
        p = (i - 1) / 2;
    }
}

template <class T, class Ord>
void CHeap<T, Ord>::pop()
{
    assert(!arr.empty());

    T temp = arr[0];
    arr[0] = arr[arr.size() - 1];
    arr[arr.size() - 1] = temp;

    arr.pop_back();

    int p = 0;
    Ord fun;

    while(true)
    {
        int l = p * 2 + 1;
        int r = p * 2 + 2;
        int val = p;

        if(l < arr.size() && fun(arr[l], arr[val]))
            val = l;

        if(r < arr.size() && fun(arr[r], arr[val]))
            val = r;

        if(val != p)
        {
            T temp = arr[p];
            arr[p] = arr[val];
            arr[val] = temp;

            p = val;
        }
        else
            break;
    }
}

template <class T, class Ord>
T& CHeap<T, Ord>::top()
{
    assert(!arr.empty());
    return arr[0];
}

template <class T, class Ord>
bool CHeap<T, Ord>::empty()
{
    return arr.empty();
}

template <class T, class Ord>
int CHeap<T, Ord>::size()
{
    return arr.size();
}

int main()
{
    CHeap<int, mayor> h;

    h.push(40);
    h.push(70);
    h.push(20);
    h.push(90);
    h.push(50);

    cout << "Top: " << h.top() << endl;

    h.pop();

    cout << "Top despues de pop: " << h.top() << endl;

    return 0;
}
