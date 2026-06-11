#include<bits/stdc++.h>
#include<iomanip>
#include<iostream>
using namespace std;

template <typename K>
struct node{
    K key;
    // V val;
    node* up;
    node* down;
    node* left;
    node* right;

    node(K k) : key(k), up(nullptr), down(nullptr), left(nullptr), right(nullptr) {}
};


template <typename K>
class skiplist{

public :
    node<K>* topleft;
    node<K>* topright;
    int height;


    K POS_INF;
    K NEG_INF;


    skiplist() {

        POS_INF = (K)999999;
        NEG_INF = (K)-999999;

        topleft = new node<K>(NEG_INF);
        topright = new node<K>(POS_INF);
        topleft->right = topright;
        topright->left = topleft;
        height = 1;
    }

    node<K>* mysearch(K k) {
        node<K>*ptr = topleft;
        while(true) {
            // while(ptr->right!=nullptr && ptr->key < k) 
            while(ptr->right!=nullptr && ptr->right->key < k) {
                ptr = ptr->right;
            }
            // ptr = ptr->left;
            if (ptr->down == nullptr) {
                return ptr;
            }
            ptr = ptr->down;
        }
        return ptr;
    }

    bool search(K k) {
        if (mysearch(k)!=nullptr && mysearch(k)->right!=nullptr && mysearch(k)->right->key == k)
            return true;
        return false;
    }

    void insert(K k, int w) {
        // w = w+1;
        if (w>height) {
            while(height<w) {
                node<K>*addthis = new node<K>(NEG_INF);
                // height++;
                topleft->up = addthis;
                addthis->down = topleft;
                node<K>*thistoo = new node<K>(POS_INF);
                addthis->right = thistoo;
                thistoo->left = addthis;
                node<K>*just = topleft;
                while(just->key != POS_INF)
                    just = just->right;
                just->up = thistoo;
                thistoo->down = just;
                topleft = addthis;

                height++;
            }
        }



        node<K>*ptr = mysearch(k);
        node<K>*baby = new node<K>(k);
        baby->left = ptr;
        baby->right = ptr->right;
        ptr->right->left = baby;
        ptr->right = baby;

        for (int i=0; i<w-1; i++) {
            while (ptr->up == nullptr) {
                ptr = ptr->left;
            }
            ptr = ptr->up;

            node<K>*putin = new node<K>(k);
            putin->left = ptr;
            putin->right = ptr->right;
            ptr->right->left = putin;
            ptr->right = putin;
            baby->up = putin;
            putin->down = baby;
            baby = putin;
        }
    }

    bool mydelete(K k) {
        if (search(k) == false)
            return false;
        
        else {
            node<K>* ptr = mysearch(k)->right;
            // node<K>* ptrup = ptr;
            while(ptr!=nullptr) {
                node<K>* upnode = ptr->up;

                ptr->right->left = ptr->left;
                ptr->left->right = ptr->right;
                delete ptr;
                ptr = upnode;
            }


            return true;
        }

    }


    void print() {
        node<K>* ptr = topleft;
        node<K>* save = ptr;
        int h = height;
    
        while(ptr!=nullptr) {
            if (ptr->right->key != POS_INF) {
                cout << "Level " << h << ": ";
                node<K>* curr = ptr->right;
                while(curr->key!= POS_INF) {
                    cout << curr->key << " ";
                    curr = curr->right;
                }
                cout << "\n";
            }
            ptr = ptr->down;
            h--;
        }
    }
};

template<typename T>
void processqueries() {
    int maxl;
    cin >> maxl;

    string s;
    cin.ignore();
    getline(cin, s);

    string coin_flips ="";
    for (char c : s) {
        if (c == '0' || c == '1')
            coin_flips += c;
    }

    int n;
    cin >> n;

    skiplist<T> myskip;
    int coin_idx = 0;

    while(n--) {
        string z;
        cin >> z;

        if (z == "insert") {
            T c; cin >> c;
            int target_w = 1;
            while(coin_idx < coin_flips.length()) {
                char flip = coin_flips[coin_idx++];
                if (flip == '1')
                    target_w++;
                else
                    break;
            }

            if (target_w > maxl)
                target_w = maxl;

            myskip.insert(c, target_w);
            cout << "Inserted\n";
        }
        else if (z == "delete") {
            T c; cin >> c;
            if ( myskip.mydelete(c) )
                cout << "Deleted\n";
            else
                cout << "Not Found\n";
        }
        else if (z== "search") {
            T c; cin >> c;
            if (myskip.search(c))
                cout << "Found\n";
            else
                cout << "Not Found\n";
        }
        else if (z == "print") {
            myskip.print();
        }
    }

}


int main() {
    string s;
    cin >> s;
    if (s == "int") {
        processqueries<int>();
    }
    if (s == "float") {
        cout << fixed;
        cout.precision(6);
        
        processqueries<float>();
    }
    return 0;
}