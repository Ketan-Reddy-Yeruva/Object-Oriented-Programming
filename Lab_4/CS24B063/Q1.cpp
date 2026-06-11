#include <iostream>
using namespace std;



class PowerFailure{
public :
    string s;
    PowerFailure() {
    cout << "ERR_POWER" << "\n";
    }
};
    

class OutOfStock {
public :
    string s;
    OutOfStock() {
    cout << "ERR_EMPTY" << "\n";
    }
};



class WarehouseFull {
public :
    string s;
    WarehouseFull() {
    cout << "ERR_FULL" << "\n";
    }
};

    class Overloaded {
    public :
        string s;
        Overloaded() {
            cout << "ERR_WEIGHT" << "\n";
        }
    };




template <typename T>
struct Box {
    T data;
    int weight;
};


template <typename T>
class Storage {

public :
    //int thecapacity;


// class OutOfStock {
// public :
//     string s;
//     OutOfStock() {
//     cout << "ERR_EMPTY" << "\n";
//     }
// };

    // int bottom;
    int top;
    int currsize;
    int maxlimit;
    Box<T>* arr;

    Storage() : top(-1), currsize(0), arr(new Box<T>[100]) {};
    Storage(int inshit) : top(-1), currsize(0), maxlimit(inshit), arr(new Box<T>[inshit]) {};
    void push(T item, int inweight) {
        top++;
        arr[top].data = item;
        arr[top].weight = inweight;
        currsize++;
    }

    Box<T> pop() {
        if (currsize <= 0)
            throw OutOfStock();
        currsize--;
        cout << arr[top].data << "\n";
        top--;
        return arr[top+1];
    }

    int currentsize() {
        return currsize;
    }

};


template <typename T>
class Warehouse {
public :

    // class PowerFailure{
    //     cout << "ERR_POWER" << "\n";
    // };
    // class OutOfStock {
    //     cout << "ERR_EMPTY" << "\n";
    // };
    // class WarehouseFull {
    //     cout << "ERR_FULL" << "\n";
    // };
    // class Overloaded {
    //     cout << "ERR_WEIGHT" << "\n";
    // };

    Storage<T> myhome;
    int currcapacity;
    int maxCapacity;
    int maxWeight;
    int currentEnergy;
    int currentWeight;

    Warehouse(int m, int n, int z) : myhome(m), maxCapacity(m), maxWeight(n), currentEnergy(z) {};
    void dispatch() {
        // if (k==1) {
        if (currentEnergy < 2)
            throw PowerFailure();
        if (myhome.currsize <= 0)
            throw OutOfStock();
        currentEnergy = currentEnergy - 2;
        currentWeight = currentWeight - myhome.arr[currcapacity-1].weight;
        currcapacity--;
        Box<T> bruh = myhome.pop();
        // }

    }

    void receive(T data, int x) {
        if (currcapacity == maxCapacity)
            throw WarehouseFull();

        if (maxWeight < currentWeight + x)
            throw Overloaded();
        myhome.push(data, x);
        currcapacity++;
        
    }

    void recharge(int x) {
        currentEnergy = currentEnergy + x;
    }

    void bulkDispatch(int k) {
        // attempts to remove k items iteratively
        // by applying standard Dispatch checks
        // (energy first check, then empty check)


        // use try catch
        if (k>currcapacity)
            throw OutOfStock();
        for (int i=0; i<k; i++) {
            dispatch();
        }

    }

};

int main(){
    int incap, inmax, inen;
    char intype;
    cin >> incap >> inmax >> inen >> intype;
    int N; cin >> N;
    if (intype == 'I') {
        Warehouse<int> mywarehouse(incap, inmax, inen);

        while(N--) {
            int x; cin >> x;
            if (x==1) {
                
                int y, z;
                cin >> y >> z;
                try {
                mywarehouse.receive(y, z);
                }
                catch (...) {

                }
            }

            if (x==2) {
                try {
                mywarehouse.dispatch();
                }
                catch (...) {

                }
            }

            if (x==3) {
                int y; cin >> y;
                try {
                mywarehouse.recharge(y);
                }
                catch(...) {

                }
            }

            if (x==4) {
                int y; cin >> y;
                if (y==1) {
                    try {
                    mywarehouse.bulkDispatch(y);
                    }
                    catch(...) {

                    }
                }
            }
        }
    }

    // if (intype == 'C') {
    //     Warehouse<char> mywarehouse(incap, inmax, inen);

    //     while(N--) {
    //         int x; cin >> x;
    //         if (x==1) {
    //             char y;
    //             int z;
    //             cin >> y >> z;
    //             try {
    //             mywarehouse.receive(y, z);
    //             }
    //             catch (...) {

    //             }
    //         }

    //         if (x==2) {
    //             try {
    //             mywarehouse.dispatch();
    //             }
    //             catch (...) {

    //             }
    //         }

    //         if (x==3) {
    //             int y; cin >> y;
    //             try {
    //             mywarehouse.recharge(y);
    //             }
    //             catch(...) {

    //             }
    //         }

    //         if (x==4) {
    //             int y; cin >> y;

    //         }
    //     }        
    // }

    return 0;
}
