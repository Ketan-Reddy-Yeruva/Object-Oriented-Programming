#include<bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

struct Item {
    int weight;
    int value;
};

class Knapsack {
private :
    int capacity;
    vector<Item> items;
    vector<vector<int>>dp;

public :
    Knapsack(int cap) : capacity(cap){}

    void addItem(int weight, int value) {
        Item myitem;
        myitem.weight = weight;
        myitem.value = value;
        items.push_back(myitem);
    }

    int solve() {
        // number of rows in dp should be items.size()
        // number of columns in dp should be capacity+1
        for (int i=0; i<items.size(); i++) {
            vector<int>bruh(capacity+1, 0);
            dp.push_back(bruh);
        }

        for (int i=0; i<capacity+1; i++) {
            if (items[0].weight <= i)
                dp[0][i] = items[0].value;
        }

        for (int i=1; i<items.size(); i++) {
            for (int j=1; j<capacity+1; j++) {
                dp[i][j] = max(dp[i][j-1], dp[i-1][j]); //////////////////////////////////
                if (j >= items[i].weight)
                    dp[i][j] = max(dp[i][j], dp[i-1][j-items[i].weight] + items[i].value);
            }
        }
        return dp[items.size()-1][capacity];
    }

    void print() {
        int p = dp.size();
        int q = dp[0].size();
        for (int i=0; i<p; i++) {
            for (int j=0; j<q; j++) {
                cout << dp[i][j] << " ";
            }
            cout << "\n";
        }
    }

    void backtrace() {
        vector<int>data;
        int y = capacity;
        int x = items.size() - 1;
        int ans = dp[x][y];
        while(x>0 || y>0) {
            while(x>=1 && dp[x-1][y] == ans) {
                x--;
            }
            while(y>=1 && dp[x][y-1] == ans) {
                y--;
            }
            if (y>0)
                data.push_back(x);
            ans = ans - items[x].value;
            y = y - items[x].weight;
        }
        cout << data.size() << " ";
        for (int i = data.size()-1; i>=0; i--) {
            cout << data[i] << " ";
        }
        cout << "\n";
    }

};


class HouseRobber {
private :
    vector<int> houses;
    vector<int> dp;

public :
    HouseRobber(vector<int> houseValues) : houses(houseValues) {}

    int solve() {
        dp.resize(houses.size(), 0);
        dp[0] = houses[0];
        dp[1] = max(houses[0], houses[1]);
        for (int i=2; i<houses.size(); i++) {
            dp[i] = max(dp[i-1], dp[i-2]+houses[i]);
        }
        return dp[houses.size()-1];
    }

    void print() {
        for (int x : dp)
            cout << x << " ";
        cout << "\n";
    }

    void backtrace() {
        int ans = dp[dp.size()-1];
        int x = dp.size()-1;
        vector<int>data;

        while(x>=0) {
            while (x>0 && ans == dp[x-1])
                x--;
            if (houses[x]>0)
            data.push_back(x);

            ans = dp[x] - houses[x];
            x=x-2;
        }

        cout << data.size() << " ";
        for (int i=data.size()-1; i>=0; i--) {
            cout << data[i] << " ";
        }
        cout << "\n";
    }

};

class TwoSets {
private :
    int n;
    vector<vector<int>>dp;
public :
    TwoSets(int x) : n(x) {}

    int solve() {
        if (n%4==1 || n%4 ==2)
            return 0;
        if (n==3)
            return 1;
        if (n==4)
            return 1;
        int target = n*(n+1)/4;
        for (int i=0; i<n; i++) {
            dp.push_back(vector<int>(target+1, 0));
        }
        dp[0][0] = 1;
        dp[1][1] = 1;
        for (int i = 0; i<n; i++) {
            dp[i][0] = 1; 
            if (i>0)
                dp[i][1] = 1;
        }
        for (int i=1; i<n; i++) {
            for (int j=1; j<target+1; j++) {
                dp[i][j] = dp[i-1][j];
                if (j>=i)
                    dp[i][j] = (dp[i-1][j] + dp[i-1][j-i])%MOD;
            }
        }
        return dp[n-1][target];
        
    }
     
    void print() {
        for (int i=0; i<n; i++) {
            for (int j=0; j<(n*(n+1)/4) + 1; j++) {
                cout << dp[i][j] << " ";
            }
            cout << "\n";
        }
    }
};

int main() {
    int problem;
    cin >> problem;
    if (problem == 1)
    {
    /* read Knapsack input, create object, execute commands
    */
    int N, W;
    cin >> N >> W;

    Knapsack mysack(W);
    for (int i=0; i<N; i++) {
        int a,b;
        cin >> a >> b;
        mysack.addItem(a,b);
    }
    string cmd;
    while (cin >> cmd && cmd != "end") {
        if (cmd == "solve") 
        { /* call solve() and prints
        final answer only */ 
            cout << mysack.solve() << "\n";
            // mysack.print();
        }

        if (cmd == "backtrace") 
        { /* call backtrace() and prints
        recovered solution*/ 
            mysack.backtrace();
        }
    }    


    return 0;
    }



    if (problem == 2)
    {
    /* read HouseRobber input, create object, execute
    commands */
    // cout << "bruh";
    int n;
    cin >> n;
    vector<int>input(n);
    for (int i=0; i<n; i++)
        cin >> input[i];

    HouseRobber robber(input);

    string cmd;
    while (cin >> cmd && cmd != "end") {
        if (cmd == "solve") 
        { /* call solve() and prints
        final answer only */ 
            cout << robber.solve() << "\n";
            // mysack.print();
        }

        if (cmd == "backtrace") 
        { /* call backtrace() and prints
        recovered solution*/ 
            robber.backtrace();
        }
    }     

    return 0;
    }

    if (problem == 3)
    {
    /* read TwoSets input, create object, execute commands */
    int n;
    cin >> n;
    TwoSets mysets(n);

    string cmd;
    while (cin >> cmd && cmd != "end") {
        if (cmd == "solve") 
        { /* call solve() and prints
        final answer only */ 
        cout << mysets.solve() << "\n";
        }

        if (cmd == "backtrace") 
        { /* call backtrace() and prints
        recovered solution*/ 
        }
    }    
    return 0;
    }



}