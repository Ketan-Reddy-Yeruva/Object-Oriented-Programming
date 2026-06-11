// You Do NOT Suppose to Change the Starter Template except the Mentioned Parts.
// But if you do then I'm not responsible for your failed testcases.
// It is a Very Easy to do Lab Assignment. Best of Luck...

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

struct Order {
    string user;
    int qty;
    double price;
};

class Book {
public:
    string ticker;
    vector<Order> buy, sell;
    Book(string t) : ticker(t) {}
};

struct Company {
    string cname;
    int cnt = 0;
};


struct Trader {
    string traname;
    int qua = 0;
};

int findcomp (vector<Company>&compvec, string &in) {
    for (int i=0; i<compvec.size(); i++) {
        if (compvec[i].cname == in)
            return i;
    }
    return -1;
}

int findtrader (vector<Trader>&traders, string &in) {
    for (int i=0; i<traders.size(); i++) {
        if (traders[i].traname == in)
            return i;
    }
    return -1;
}

int findbook (vector<Book>&books, string &in) {
    for (int i=0; i<books.size(); i++) {
        if (books[i].ticker == in)
            return i;
    }
    return -1;    
}

void part1() {
    string file;
    cin >> file;
    cin.ignore(1000, '\n');
    // Write your Solution Below

    vector<Company>compvec;

    ifstream myin(file);
    string line;

    while(getline(myin, line)) {
        stringstream ss(line);
        string type,username,compticker,quanty,price;
        
        if (!getline(ss, type, ',')) continue;
        if (!getline(ss, username, ',')) continue;
        if (!getline(ss, compticker, ',')) continue;
        if (!getline(ss, quanty, ',')) continue;
        if (!getline(ss, price, ',')) continue;

        int ind = findcomp(compvec, compticker);
        if (ind == -1) {
            Company c;
            c.cname = compticker;
            c.cnt = 1;
            compvec.push_back(c);
        }
        else {
            compvec[ind].cnt++;
        }
    }
    for (int i = 0; i<compvec.size(); i++) {
        for (int j=i+1; j<compvec.size(); j++) {
            if (compvec[i].cname > compvec[j].cname)
                swap(compvec[i], compvec[j]);
        }
    }
    for (int i=0; i<compvec.size(); i++) {
        cout << compvec[i].cname << " " << compvec[i].cnt << "\n";
    }
    myin.close();
    return;

}

void part2() {
    string file;
    cin >> file;
    cin.ignore(1000, '\n');
    // Write your Solution Below

    vector<Trader>traders;
    ifstream myin(file);
    string line;
    
    while(getline(myin,line)) {
        stringstream ss(line);
        string type,username,compticker,quanty,price;

        if (!getline(ss, type, ',')) continue;
        if (!getline(ss, username, ',')) continue;
        if (!getline(ss, compticker, ',')) continue;
        if (!getline(ss, quanty, ',')) continue;
        if (!getline(ss, price, ',')) continue;

        int ind = findtrader(traders, username);
        if (ind == -1) {
            Trader t;
            t.traname = username;
            t.qua = stoi(quanty);
            traders.push_back(t);
        }
        else {
            traders[ind].qua = traders[ind].qua + stoi(quanty);

        }
    }

    
    string q;
    while(getline(cin,q)) {
        //cin >> q;
        q.pop_back();
        if (findtrader(traders, q) == -1) {
            cout << q << " " << 0 << "\n";
        }
        else {
            int x = findtrader(traders,q);
            cout << traders[x].traname << " " << traders[x].qua << "\n";
        }
        //cin.igno
    }
    myin.close();
    return ;
    for (int i=0; i<traders.size(); i++) {
        cout << traders[i].traname << " " << traders[i].qua << "\n";
    }
    return;
     
}

void part3() {
    string filePath = "./actual_output/Q1/CSV/";
    string YOUR_ROLL_NUMBER = "CS24B063"; // Change with Your Actual Roll Number
    string fileName;
    cin >> fileName;
    string file = filePath + YOUR_ROLL_NUMBER + "/" + fileName;
    cin.ignore(1000, '\n');
    // Write your Solution Below

    vector<Book>fin;
    

    ofstream myout(file);

    myout << "Ticker,Seller,Buyer,Qty,Price,Time\n";
    int time = -1;

    string q;
    while(getline(cin,q)) {
        q.pop_back();
        stringstream ss(q);
        string Type, Person ,Ticker ,myq ,MyPrice, Time;
        double Price;
        int Qty;
        //double Price;
        if (!getline(ss, Type, ' ')) continue;
        if (!getline(ss, Person, ' ')) continue;
        if (!getline(ss, Ticker, ' ')) continue;
        if (!getline(ss, myq, ' ')) continue;
        if (!getline(ss, MyPrice, ' ')) continue;

        Price = stod(MyPrice);
        Qty = stoi(myq);
        int index = findbook(fin, Ticker);
        if (index == -1) {
            Book b(Ticker);
            //b.ticker = Ticker;
            Order z;
            z.price = Price;
            z.user = Person;
            z.qty = stoi(myq);
            if (Type == "BUY") {
                b.buy.push_back(z);
            }

            else {
                b.sell.push_back(z);
            }
            fin.push_back(b);
        }

        else {
            // consider fin[index];
            if (Type == "BUY") {
                auto it = fin[index].sell.begin();
                while(Qty>0) {
                // while(Qty>0 && it != fin[index].sell.end()) {
                    int i = (it - fin[index].sell.begin());
                //for (auto it = fin[index].sell.begin())
                //for (int i=0; i<fin[index].sell.size(); i++) {




                    double minsell = 1000000.00;
                    // int min_ind = 0;
                    int k = 0;
                    for (int j=0; j<fin[index].sell.size(); j++) {
                        if (j==0)
                            minsell = fin[index].sell[0].price;
                        if (minsell > fin[index].sell[j].price) {
                            k = j;
                            minsell = fin[index].sell[j].price;
                        }
                        // minsell = min(minsell, fin[index].sell[j].price);
                    }

                    if (minsell <= Price && k>=0) {
                        time++;
                        if (Qty <= fin[index].sell[k].qty) {
                            myout << Ticker << "," << fin[index].sell[k].user
                                    << "," << Person << "," << Qty << ","
                                    << fixed << setprecision(2) <<
                                    fin[index].sell[k].price << "," << int(time) << "\n";
                            
                            // it = fin[index].sell.erase(fin[index].sell.begin() + k);
                            // Qty = Qty - fin[index].sell[k].qty;   
                            fin[index].sell[k].qty = fin[index].sell[k].qty - Qty;   
                            Qty = 0;                                  
                        }
                        else {
                            myout << Ticker << "," << fin[index].sell[k].user
                                    << "," << Person << "," << fin[index].sell[k].qty << ","
                                    << fixed << setprecision(2) <<
                                    fin[index].sell[k].price <<  "," << int(time) << "\n";

                            //auto it = fin[index].sell.begin() + i;
                            it = fin[index].sell.erase(fin[index].sell.begin() + k);
                            Qty = Qty - fin[index].sell[i].qty;
                        }                        
                    }


                    else {
                        // Book b(Ticker);
                        //b.ticker = Ticker;
                        Order z;
                        z.price = Price;
                        z.user = Person;
                        z.qty = Qty;
                        // b.buy.push_back(z);
                        fin[index].buy.push_back(z);
                        break;
                    }








                    // if (Price >= fin[index].sell[i].price) {
                    //     time++;
                    //     if (Qty <= fin[index].sell[i].qty) {
                    //         myout << Ticker << "," << fin[index].sell[i].user
                    //                 << "," << Person << "," << Qty << ","
                    //                 << fixed << setprecision(2) <<
                    //                 fin[index].sell[i].price << "," << int(time) << "\n";
                    //         Qty = 0;
                    //         it = fin[index].sell.erase(fin[index].sell.begin() + i);
                    //         Qty = Qty - fin[index].sell[i].qty;                                    
                    //     }
                    //     else {
                    //         myout << Ticker << "," << fin[index].sell[i].user
                    //                 << "," << Person << "," << fin[index].sell[i].qty << ","
                    //                 << fixed << setprecision(2) <<
                    //                 fin[index].sell[i].price <<  "," << int(time) << "\n";

                    //         //auto it = fin[index].sell.begin() + i;
                    //         it = fin[index].sell.erase(fin[index].sell.begin() + i);
                    //         Qty = Qty - fin[index].sell[i].qty;
                    //     }
                    // }


                }
            }


            // now, incoming sell order ==> look in buy books
            // else, push in sell order book
            else{

                auto it = fin[index].buy.begin();
                while(Qty>0) {
                // while(Qty>0 && it != fin[index].buy.end()) {
                    int i = (it - fin[index].buy.begin());
                //for (auto it = fin[index].sell.begin())
                //for (int i=0; i<fin[index].sell.size(); i++) {




                    double maxbuy = -1000000.00;
                    // int min_ind = 0;
                    int k = 0;
                    for (int j=0; j<fin[index].buy.size(); j++) {
                        if (j==0)
                            maxbuy = fin[index].buy[0].price;
                        if (maxbuy < fin[index].buy[j].price) {
                            k = j;
                            maxbuy = fin[index].buy[j].price;
                        }
                        // minsell = min(minsell, fin[index].sell[j].price);
                    }

                    if (maxbuy>=Price && k>=0) {
                        time++;
                        if (Qty <= fin[index].buy[k].qty) {
                            myout << Ticker << "," << Person
                                    << "," << fin[index].buy[k].user << "," << Qty << ","
                                    << fixed << setprecision(2) <<
                                    Price << "," << int(time) << "\n";
                            
                            // it = fin[index].sell.erase(fin[index].sell.begin() + k);
                            // Qty = Qty - fin[index].sell[k].qty;   
                            fin[index].buy[k].qty = fin[index].buy[k].qty - Qty;    
                            Qty = 0;                                 
                        }
                        else {
                            myout << Ticker << "," << Person
                                    << "," << fin[index].buy[k].user << "," << fin[index].buy[k].qty << ","
                                    << fixed << setprecision(2) <<
                                    Price <<  "," << int(time) << "\n";

                            //auto it = fin[index].sell.begin() + i;
                            it = fin[index].buy.erase(fin[index].buy.begin() + k);
                            Qty = Qty - fin[index].buy[k].qty;
                        }                        
                    }


                    else {
                        // Book b(Ticker);
                        //b.ticker = Ticker;
                        Order z;
                        z.price = Price;
                        z.user = Person;
                        z.qty = Qty;
                        // b.buy.push_back(z);
                        fin[index].sell.push_back(z);
                        break;
                    }






                // auto it = fin[index].buy.begin();
                // while(Qty>0 && it != fin[index].buy.end()) {
                //     int i = (it - fin[index].buy.begin());
                //for (auto it = fin[index].sell.begin())
                //for (int i=0; i<fin[index].sell.size(); i++) {
                    
                    // if (Price <= fin[index].buy[i].price) {
                    //     time++;
                    //     if (Qty <= fin[index].buy[i].qty) {
                    //         myout << Ticker << "," << Person
                    //                 << "," << fin[index].buy[i].user << "," << Qty << ","
                    //                 << fixed << setprecision(2) <<
                    //                 Price <<  "," << int(time) << "\n";
                    //             Qty = 0;
                    //         // it = fin[index].buy.erase(fin[index].buy.begin() + i);
                    //         // Qty = Qty - fin[index].buy[i].qty;
                    //     }
                    //     else {
                    //         myout << Ticker << "," << Person
                    //                 << "," << fin[index].buy[i].user << "," << fin[index].buy[i].qty << ","
                    //                 << fixed << setprecision(2) <<
                    //                 Price <<  "," << int(time) << "\n";

                    //         //auto it = fin[index].sell.begin() + i;
                    //         it = fin[index].buy.erase(fin[index].buy.begin() + i);
                    //         Qty = Qty - fin[index].buy[i].qty;
                    //     }
                    // }


                }
            }
        }
    }

     
}

int main() {
    string part;
    cin >> part;
    
    if (part == "P1") {
        part1();
    } else if (part == "P2") {
        part2();
    } else {
        part3();
    }
    return 0;
}
