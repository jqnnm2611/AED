#include <iostream>
#include <vector>
#include <thread>
#include <functional>


void mergeSort(vector<int>& v, int ini, int fin, int nt)
{
    if(ini >= fin) return;

    int mid = (ini + fin) / 2;

    if(nt <= 1)
    {
        // Ordenamiento secuencial
        mergeSort(v, ini, mid, 1);
        mergeSort(v, mid + 1, fin, 1);
    }
    else
    {
        int leftThreads = nt / 2;
        int rightThreads = nt - leftThreads;

        // Crear thread para la mitad izquierda
        thread t(mergeSort, ref(v), ini, mid, leftThreads);

        // El hilo principal ordena la mitad derecha
        mergeSort(v, mid + 1, fin, rightThreads);

        // Esperar al thread izquierdo
        t.join();
    }

    // Combinar las dos mitades
    merge(v, ini, mid, fin);
}


int main()
{
    vector<int> v = {8, 3, 5, 1, 9, 2, 7, 4};

    int nt = thread::hardware_concurrency();

    if(nt == 0) nt = 4;

    if(!v.empty())
        mergeSort(v, 0, v.size() - 1, nt);

    for(int x : v)
        cout << x << " ";

    return 0;
}
