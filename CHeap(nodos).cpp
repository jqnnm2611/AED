
#include <iostream>
#include <assert.h>
using namespace std;

struct mayor
{
    bool operator()(int a, int b) {
        return a > b;
    }
};

struct menor
{
    bool operator()(int a, int b) {
        return a < b;
    }
};

struct CNode
{
    CNode(int v)
    {
        value = v;
        left = right = parent = 0;
    }

    int value;
    CNode *left, *right, *parent;
};

template <class O>
class CHeap
{
    public:
        CHeap();
        ~CHeap();
        void push(int x);
        void pop();
        void rem(int x);
        int& top();
        bool empty();
        int size();
        void print();

    private:
        CNode *root, *next;
        int elem;

        CNode* node(int pos);
        void updateNext();
        void destroy(CNode* p);
};

template <class O>
CHeap<O>::CHeap()
{
    root = next = 0;
    elem = 0;
}

template <class O>
CHeap<O>::~CHeap()
{
    destroy(root);
}

template <class O>
CNode* CHeap<O>::node(int pos)
{
    int n = pos + 1;
    int mask = 1;

    while(mask <= n / 2)
        mask *= 2;

    mask /= 2;

    CNode* p = root;

    while(mask > 0)
    {
        if(n & mask)
            p = p->right;
        else
            p = p->left;

        mask /= 2;
    }

    return p;
}

template <class O>
void CHeap<O>::updateNext()
{
    if(elem == 0)
        next = 0;
    else
        next = node((elem - 1) / 2);
}

template <class O>
void CHeap<O>::destroy(CNode* p)
{
    if(!p) return;

    destroy(p->left);
    destroy(p->right);
    delete p;
}

template <class O>
void CHeap<O>::push(int x)
{
    if(elem == 0)
    {
        root = new CNode(x);
        next = root;
        elem++;
        return;
    }

    CNode* nuevo = new CNode(x);

    if(next->left == 0)
    {
        next->left = nuevo;
        nuevo->parent = next;
    }
    else
    {
        next->right = nuevo;
        nuevo->parent = next;
    }

    elem++;
    updateNext();

    CNode* p = nuevo;
    O fun;

    while(p->parent && fun(p->value, p->parent->value))
    {
        int temp = p->value;
        p->value = p->parent->value;
        p->parent->value = temp;

        p = p->parent;
    }
}

template <class O>
void CHeap<O>::pop()
{
    assert(elem > 0);

    CNode* last = node(elem - 1);

    if(last == root)
    {
        delete root;
        root = next = 0;
        elem = 0;
        return;
    }

    root->value = last->value;

    CNode* par = last->parent;

    if(par->left == last)
        par->left = 0;
    else
        par->right = 0;

    delete last;
    elem--;

    updateNext();

    CNode* p = root;
    O fun;

    while(p)
    {
        CNode* val = p;

        if(p->left && fun(p->left->value, val->value))
            val = p->left;

        if(p->right && fun(p->right->value, val->value))
            val = p->right;

        if(val == p)
            break;

        int temp = p->value;
        p->value = val->value;
        val->value = temp;

        p = val;
    }
}

template <class O>
void CHeap<O>::rem(int x)
{
    if(elem == 0) return;

    int pos = 0;

    while(pos < elem && node(pos)->value != x)
        pos++;

    if(pos == elem) return;

    if(pos == 0)
    {
        pop();
        return;
    }

    CNode* target = node(pos);
    CNode* last = node(elem - 1);

    if(target != last)
        target->value = last->value;

    CNode* par = last->parent;

    if(par->left == last)
        par->left = 0;
    else
        par->right = 0;

    delete last;
    elem--;

    updateNext();

    O fun;

    if(target != last && target->parent &&
       fun(target->value, target->parent->value))
    {
        CNode* p = target;

        while(p->parent && fun(p->value, p->parent->value))
        {
            int temp = p->value;
            p->value = p->parent->value;
            p->parent->value = temp;

            p = p->parent;
        }
    }
    else if(target != last)
    {
        CNode* p = target;

        while(p)
        {
            CNode* val = p;

            if(p->left && fun(p->left->value, val->value))
                val = p->left;

            if(p->right && fun(p->right->value, val->value))
                val = p->right;

            if(val == p)
                break;

            int temp = p->value;
            p->value = val->value;
            val->value = temp;

            p = val;
        }
    }
}

template <class O>
int& CHeap<O>::top()
{
    assert(elem > 0);
    return root->value;
}

template <class O>
bool CHeap<O>::empty()
{
    return elem == 0;
}

template <class O>
int CHeap<O>::size()
{
    return elem;
}

template <class O>
void CHeap<O>::print()
{
    for(int i = 0; i < elem; i++)
        cout << node(i)->value << ' ';

    cout << endl;
}

int main()
{
    CHeap<mayor> h;

    h.push(40);
    h.push(70);
    h.push(20);
    h.push(90);
    h.push(50);
    h.push(85);

    h.print();

    h.pop();
    h.print();

    h.rem(50);
    h.print();

    cout << "Top: " << h.top() << endl;
    cout << "Size: " << h.size() << endl;

    return 0;
}
