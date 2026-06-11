#include <bits/stdc++.h>
using namespace std;


class Book {
private :
    string title;
    string author;
    int year;
    int price;

public :
    // Book(string t, string a, int y, int p) {
    //     title = t; author = a; year = y; price = p;
    // }
    // Book()
    void addTitle(string t) {title = t;}
    void addAuthor(string a) {author = a;}
    void addYear(int y) {year = y;}
    void addPrice(int p) {price = p;}

    string getTitle() {return title;}
    string getAuthor() {return author;}
    int getYear() {return year;}
    int getPrice() {return price;}


    void printBook() {
        cout << getTitle() << " " << getAuthor() << " " << getYear() << " " << getPrice();
        cout << "\n"; 
    }

};

class Node {
public :
    Node* next = nullptr;
    Book val;

    Node(Node* future, Book b) {
        next = future;
        val = b;
    }

};


class Bookshelf {
public :
    Node* head = nullptr;
    Node* tail = nullptr;
    int number = 0;

    bool checkEmpty() {
        if (head == nullptr)
            return true;
        return false;
    }

    virtual void addBook(Book b) = 0;
    virtual void removeBook(int n) = 0;
    virtual void list() = 0;
    virtual void reverse() = 0;
    virtual void reverseK(int k) = 0;

};

class VerticalBookshelf : public Bookshelf {
public :
/// head is first one (leftmost one) in a->b->c->d  (HEAD IS a)
/// add and remove at a only
    void addBook(Book b) {
        Node* temp = new Node(nullptr, b);
        if (head!=nullptr) {
            Node* save = head;
            head = temp;
            temp->next = save;
        }
        else {
            head = temp;
            tail = temp;
        }
        number++;
    }

    void removeBook(int n) {
        if (number < n) {
            cout << "e" << "\n";
            return ;
        }
        else {
            Node* temp = head;
            for (int i=0; i<n; i++) {
                temp->val.printBook();
                temp = temp->next;

            }
            number = number - n;
            head = temp;
            if (head==nullptr)
                tail = nullptr;
        }
        return ;

    }

    void list() {
        Node* temp = head;
        if (temp==nullptr) {
            cout << "e" << "\n";
        }
        while(temp!=nullptr) {
            temp->val.printBook();
            temp = temp->next;
        }
    };

    void reverse() {
        Node* present = head;
        Node* past = nullptr;
        
        // Node* future = head->next;
        if (head==nullptr) {
            cout << "e" << "\n";
            return;
        }
        Node* future = head->next;

        while(present != nullptr) {
            // cout << "dead \n";
            present->next = past;
            past = present;
            present = future;
            if (future!=nullptr )
                future = future->next;
        }
        Node* save = head;
        head = tail;
        tail = head;
    };

    void reverseK(int k) {
        int z = number;
        if (head==nullptr) {
            cout << "e" << "\n";
            return ;
        }
        if (z<k) {
            return ;
        }
        // Node* start = head;
        // Node* prevtail = nullptr;
        //prevtail->next = latest_new_head;
        // a->b->c->d->e->f->g->h->null
        // k = 3
        // c->b->a->null, save d, d->e->f->g->h->i
        //  new head of bookshelf is found on first iteration only
        // new tail is not known until last iteration
        // reverse k elements each time, store that part_head, part_tail;

        int flag = 0;
        Node* curr_start = head;
        Node* prev_tail = nullptr;
        Node* curr_head = head;
        Node* curr_tail = head;
        while(z >= k) {
            Node* present = curr_start;
            Node* past = nullptr;
            Node* future = nullptr;
            if (curr_start!=nullptr)
                future = curr_start->next;
            for (int i=0; i<k; i++) {
                // curr_start, prev_tail, 
                if (i==0) {
                    // prev_tail = curr_tail;
                    curr_tail = curr_start;
                }
                if (present!=nullptr)
                    present->next = past;
                past = present;
                present = future;
                if (future!=nullptr)
                    future = future->next;
            }
            curr_head = past;
            curr_start = future;
            if (flag!=0) {
                prev_tail->next = curr_head;
            }
            if (flag==0) {
                head = past;
                flag = 1;
                // prev_tail = curr_tail;
            }
            prev_tail = curr_tail;
            z = z-k;

            cout << "the tail is  ";
            prev_tail->val.printBook();
            if (z==0) {
                tail = curr_head; 
            }

        }
    };

};



class HorizontalBookshelf : public Bookshelf {

public :
    // basically tail is back of queue (d)
    // so you can ad book at d, and remove book from a
// if it is a->b->c->d, then add at delete at head(a) and add at tail(d)
    void addBook(Book b) {
        Node* temp = new Node(nullptr, b);
        if (head!=nullptr) {
            tail->next = temp;
        }
        else {
            head = temp;
            tail = temp;
        }
        number++;
    }


    void removeBook(int n) {
        if (number < n) {
            cout << "e" << "\n";
            return ;
        }
        else {
            Node* temp = head;
            for (int i=0; i<n; i++) {
                temp->val.printBook();
                temp = temp->next;
            }
            number = number - n;
            head = temp;
            if (head==nullptr)
                tail = nullptr;
        }
        return ;

    }


    void list() {
        Node* temp = head;
        if (temp==nullptr) {
            cout << "e" << "\n";
        }
        while(temp!=nullptr) {
            temp->val.printBook();
            temp = temp->next;
        }
    };

    void reverse() {
        Node* present = head;
        Node* past = nullptr;
        // Node* future = head->next;
        if (head==nullptr) {
            cout << "e" << "\n";
            return;
        }
        Node* future = head->next;
        while(present != nullptr) {
            // cout << "dead \n";
            present->next = past;
            past = present;
            present = future;
            if (future!=nullptr)
                future = future->next;
        }
        Node* save = head;
        head = tail;
        tail = head;
    };

    void reverseK(int k) {
        int z = number;
        if (head==nullptr) {
            cout << "e" << "\n";
            return ;
        }
        if (z<k) {
            return ;
        }
        // Node* start = head;
        // Node* prevtail = nullptr;
        //prevtail->next = latest_new_head;
        // a->b->c->d->e->f->g->h->null
        // k = 3
        // c->b->a->null, save d, d->e->f->g->h->i
        //  new head of bookshelf is found on first iteration only
        // new tail is not known until last iteration
        // reverse k elements each time, store that part_head, part_tail;

        int flag = 0;
        Node* curr_start = head;
        Node* prev_tail = nullptr;
        Node* curr_head = head;
        Node* curr_tail = head;
        while(z >= k) {
            Node* present = curr_start;
            Node* past = nullptr;
            Node* future = nullptr;
            if (curr_start!=nullptr)
                future = curr_start->next;
            for (int i=0; i<k; i++) {
                // curr_start, prev_tail, 
                if (i==0) {
                    // prev_tail = curr_tail;
                    curr_tail = curr_start;
                }
                if (present!=nullptr)
                    present->next = past;
                past = present;
                present = future;
                if (future!=nullptr)
                    future = future->next;
            }
            curr_head = past;
            curr_start = future;
            if (flag!=0) {
                prev_tail->next = curr_head;
            }
            if (flag==0) {
                head = past;
                flag = 1;
                // prev_tail = curr_tail;
            }
            prev_tail = curr_tail;
            z = z-k;

            cout << "the tail is  ";
            // prev_tail->val.printBook();
            if (z==0) {
                tail = curr_head; 
            }

        }
    };

};


int main() {

    VerticalBookshelf myver;
    HorizontalBookshelf myhor;

    string s;

    while(cin) {
        cin >> s;
        if (s=="ADD") {
            char alpha;
            string name;
            string place;
            int animal;
            int thing;
            cin >> alpha >> name >> place >> animal >> thing;
            if (alpha == 'V') {
                Book bruh;
                bruh.addTitle(name);
                bruh.addAuthor(place);
                bruh.addYear(animal);
                bruh.addPrice(thing);

                myver.addBook(bruh);
            }
            else {
                Book bruh;
                bruh.addTitle(name);
                bruh.addAuthor(place);
                bruh.addYear(animal);
                bruh.addPrice(thing);

                myhor.addBook(bruh);
            }
            s="";
        }
        if (s == "REMOVE") {
            int n; cin >> n;
            char x; cin >> x;
            if (x=='V') {
                myver.removeBook(n);
            }
            else {
                myhor.removeBook(n);
            }
            s="";
        }
        if (s == "LIST") {
            char x; cin >> x;
            if (x == 'V') {
                // cout << "list v is called   ";
                // cout << "number is  " << myver.number << "\n";
                myver.list();
            }
            else {
                // cout << "list h is called   ";
                // cout << "number is  " << myver.number << "\n";
                myhor.list();
            }
            s="";
        }

        if (s== "REVERSE") {
            // cout << "reverse called  ...";
            char x; cin >> x;
            if (x=='V') {
                // cout << "v   ";
                myver.reverse();
            }
            else {
                // cout << "h    ";
                myhor.reverse();
            }
            s="";
        }

        if (s=="REVERSEK") {
            int n; char x;
            cin >> n >> x;
            if (x=='V') {
                myver.reverseK(n);
            }
            else {
                myhor.reverseK(n);
            }
            s="";
        }
        
    }

    return 0;
}
