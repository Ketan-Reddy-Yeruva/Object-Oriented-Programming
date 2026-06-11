#include <iostream>
using namespace std;

template <typename T>
int linearSearch(T* arr, int size, T key) {
    if (size==1) {
        if (arr[0] == key)
            return 0;
        return -1;
    }
    if (size==2) {
        if (arr[0] == key)
            return 0;
        if (arr[1] == key)
            return 1;     
        return -1;  
    }
    int ans = -1;
    for (int i=0; i<size; i++) {
        if (arr[i] == key) {
            ans = i;
            return i;
        }
    }
    return ans;
}

template <typename T>
int binarySearch(T* arr, int size, T key) {

    if (size==1) {
        if (arr[0] == key)
            return 0;
        return -1;
    }

    if (size==2) {
        if (arr[0] == key)
            return 0;
        if (arr[1] == key)
            return 1;
        return -1;
    }



    // int ind = -1;
    // for (int i=0; i<size; i++) {
    //     if (arr[i] == key)
    //         return i;
    // }
    // return -1;
    int l = 0;
    int h = size-1;
    int m = (l+h)/2;
    while(l<h) {
        m = (l+h)/2;
        if (key>arr[m])
            l = m+1;
        else if (key < arr[m])
            h = m-1;
        else {
            for (int i=0; i<=m; i++) {
                if (arr[i] == key)
                    return i;
            }
        }
            // return m;
    }
    m = l;

    if (arr[m] == key)
        return m;
    return -1;

}

template <typename T>
void sort(T* arr, int size) {
    if (size==1)
        return;
    if (size==2) {
        if (arr[0]>arr[1]) {
            T temp = arr[0];
            arr[0] = arr[1];
            arr[1] = temp;
        }
        return ;
    }
    for (int i=0; i<size-1; i++) {
        for (int j=0; j<size-1-i; j++) {
            if (arr[j]>arr[j+1]) {
                T temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

template <typename T>
class MagicalCrate {
    T* container;
    int size;
    int capacity;

public :
    MagicalCrate() : container(new T[2]), size(0), capacity(2) {}

    void add(T item) {
        if (size == capacity/2) {
            // double the capacity;
            capacity = capacity*2;
            T* modified = new T[capacity];
            for (int i=0; i<size; i++) {
                modified[i] = container[i];
            }
            delete[] container;
            container = modified;

        }
        container[size] = item;
        size++;

    }

    void remove() {
        if (size<=0) {
            cout << "Error: Crate is empty" << "\n";
            return ;
        }

        if (size < capacity/4  && capacity>2) {
            // half the capacity;
            capacity = capacity/2;
            if (capacity<2)
                capacity = 2;
            T* modified = new T[capacity];
            for (int i=0; i<size; i++)
                modified[i] = container[i];
            
            delete[] container;
            container = modified;
        }

        // if (size==1) {
        //     T* fine = newT[2];
        //     delete[] container;
        //     container = fine;
        // }
        T maxval = container[0];
        for (int i=0; i<size; i++) {
            if (maxval < container[i])
                maxval = container[i];
        }
        cout << maxval << "\n";
        int ind = 0;
        for (int i=0; i<size; i++) {
            if (container[i] == maxval) {
                ind = i; break;
            }
        }

        T* latest = new T[capacity];
        for (int i=0; i<ind; i++)
            latest[i] = container[i];
        for (int i=ind+1; i<size; i++) {
            latest[i-1] = container[i];
        }
        delete[] container;
        container = latest;
        size--;
        // capacity = capacity/2;
        if (size < capacity/4  && capacity>2) {
            // half the capacity;
            capacity = capacity/2;
            if (capacity<2)
                capacity = 2;
            T* modified = new T[capacity];
            for (int i=0; i<size; i++)
                modified[i] = container[i];
            
            delete[] container;
            container = modified;
        }
        // if (size>=1) {
        //     container[size-1] = 0;
        //     // size--;
        // }
        // else {
        //     cout << "Error: Crate is empty" << "\n";
        // }
    }




    int find(T item) {
        cout << linearSearch(container, size, item) << "\n";
        return 0;
    }

    void printSize() {
        cout << "Size: " << size << "\n";
    }

    void printCapacity() {
        cout << "Capacity: " << capacity << "\n";
    }

    void print() {
        for (int i=0; i<size; i++) {
            cout << container[i] << " ";
        }
        cout << "\n";
    }

};


int main(){

    string s;
    cin >> s;


    if (s=="global") {
        string p; cin >> p;
        if (p=="int") {
            int n; cin >> n;
            int* myarr = new int[n];
            for (int i=0; i<n; i++)
                cin >> myarr[i];
            int k; cin >> k;
            while(k--) {
                string x;
                cin >> x;
                if (x[0] == 'l') {
                    int y; cin >> y;
                    cout << linearSearch(myarr, n, y) << "\n";
                }
                else if (x[0] == 'b') {
                    int y; cin >> y;
                    cout << binarySearch(myarr, n, y) << "\n";
                }
                else {
                    sort(myarr, n);
                    cout << "Sorted" << "\n";
                }
            }

        }
        else {
            int n; cin >> n;
            double* myarr = new double[n];
            for (int i=0; i<n; i++)
                cin >> myarr[i];
            int k; cin >> k;
            while(k--) {
                string x;
                cin >> x;
                if (x[0] == 'l') {
                    double y; cin >> y;
                    cout << linearSearch(myarr, n, y) << "\n";
                }
                else if (x[0] == 'b') {
                    double y; cin >> y;
                    cout << binarySearch(myarr, n, y) << "\n";
                }
                else {
                    sort(myarr, n);
                    cout << "Sorted" << "\n";
                }
            }
            

        }
    }


    // NOT GLOBAL
    // THIS IS MAGICAL CRATE
    else {
        if (s =="int") {
            MagicalCrate<int> mycrate;
            while(cin) {
                string x; cin >> x;
                if (x =="add" ) {
                    int y; cin >> y;
                    mycrate.add(y);

                }
                if (x=="remove") {
                    mycrate.remove();
                }

                if (x=="find") {
                    int y; cin >> y;
                    mycrate.find(y);
                }

                if (x=="size") {
                    mycrate.printSize();
                }

                if (x=="capacity") {
                    mycrate.printCapacity();
                }

                if (x=="print") {
                    mycrate.print();
                }
            }
        }
        else {
            MagicalCrate<double> mycrate;
            while(cin) {
                string x; cin >> x;
                if (x =="add" ) {
                    double y; cin >> y;
                    mycrate.add(y);

                }
                if (x=="remove") {
                    mycrate.remove();
                }

                if (x=="find") {
                    double y; cin >> y;
                    mycrate.find(y);
                }

                if (x=="size") {
                    mycrate.printSize();
                }

                if (x=="capacity") {
                    mycrate.printCapacity();
                }

                if (x=="print") {
                    mycrate.print();
                }
            }
        }   
    }

    return 0;
}
