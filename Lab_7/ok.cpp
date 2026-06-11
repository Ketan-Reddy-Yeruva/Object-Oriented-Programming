#include <iostream>
#include <bits/stdc++.h>
using namespace std;

struct Meeting {
    int id ;
    // unique meeting identifier
    int start ;
    // start time of the meeting
    int end ;
    // end time of the meeting
    int room ;
    // assigned room number ( initially -1)
    int index ;
    // original input order (0 - indexed )
};

struct sortlist {
    bool operator()(Meeting &a, Meeting &b) {
        if (a.start != b.start)
            return a.start < b.start;
        return a.index < b.index;
    }
};

struct endcomp {
    bool operator() (const Meeting &a, const Meeting &b) const {
        if (a.end != b.end)
            return a.end > b.end;
        return a.index > b.index;
    }
};

struct comptime {
    bool operator() (const pair<int,int>&a, const pair<int,int>&b) const {
        if (a.second != b.second)
            return a.second < b.second;
        return a.first < b.first;
    }
};

struct roomsort {
    bool operator() (const Meeting &a, Meeting &b) const {
        if (a.room != b.room)
            return a.room < b.room;
        else {
            if (a.start != b.start)
                return a.start < b.start;
            return a.index < b.index;
        }
    }
};

int main() {
    // Write your code for Q1 here
    int N;
    cin >> N;

    vector<Meeting>meets;
    int x, y, z;
    int ind = 1;
    int maxmeet = 0;
    int longidmeet = 1000000;
    while(N--) {
        cin >> x >> y >> z;
        Meeting d;
        d.id = x;
        d.start = y;
        d.end = z;
        d.room = -1;
        d.index = ind;
        ind++;
        meets.push_back(d);
        if (z-y >= maxmeet) {
            if (z-y > maxmeet)
                longidmeet = x;
            if (z-y == maxmeet)
                longidmeet = min(longidmeet, x);
            maxmeet = z-y;
        }

    }

    int myans = 0;
    vector<int>roomdata(100001, 0);

    // set< pair<int, int>, vector<pair<int,int>>, comptime >roomsnotinuse;
    set< pair<int, int>, comptime >roomsnotinuse;
    // for (int i=1; i<100001; i++)
    //     roomsnotinuse.insert({i,0});
    
    sort(meets.begin(), meets.end(), sortlist());

    priority_queue< Meeting, vector<Meeting>, endcomp >pq;
    // priority_queue< Meeting, vector<Meeting, endcomp()> >pq;

    // for (auto x : meets) {
    //     pq.push(x);
    // }

    int timer = 0;
    int totsize = meets.size();
    int out = 0;
    // while(meets[out].start < meets[0].end) {
    //     pq.push(meets[out]);
    //     out++;
    // }

    
    // while(!pq.empty()) {

    //     while(!pq.empty() && pq.top().end <= timer) {
    //         Meeting y = pq.top();
    //         pq.pop();
    //         roomsnotinuse.insert({y.room, timer});
    //     }

    //     while(out < totsize)
    //     timer++;
    //     myans = max(myans, (int)pq.size());
    // }
    int curr = 1;
    while(out < totsize) {
        while (!pq.empty() && pq.top().end <= timer) {
            Meeting y = pq.top();
            pq.pop();
            roomsnotinuse.insert({y.room, timer});
            // cout << "BADD" << "\n";
            // curr = max(curr, y.room);
        }
        // set< pair<int, int>, comptime >duproomsnotinuse;
        while (out < totsize && meets[out].start == timer) {
            if (roomsnotinuse.empty()) {
                
                meets[out].room = myans+1;
                pq.push(meets[out]);
                // curr++;
                myans++;
                // cout << "FUCK" << "\n";
            }
            else {
            auto it = roomsnotinuse.begin();
            meets[out].room = (*it).first;
            roomsnotinuse.erase(roomsnotinuse.begin());
            pq.push(meets[out]);
            // cout << "OH NO" <<"\n";
            }
            out++;
        }
        timer++;
        myans = max(myans, (int)pq.size());
        // for (int i=0; i<(pq).size(); i++) {
        //     cout << hmm.first << "  " << hmm.second << "\n";
        // // }
        // cout << "DONEEEE" <<"\n";
        // curr = myans;
    }


    int Q;
    cin >> Q;
    while (Q--) {
        string query;
        cin >> query;

        if (query == "sortedlist") {
            sort(meets.begin(), meets.end(), sortlist());
            for (auto x : meets) {
                cout << "Meeting " << x.id << " " << "[" << x.start << "," << x.end << "]" << "\n";
            }
        }

        else if (query == "schedule") {
            sort(meets.begin(), meets.end(), roomsort());
            for (auto m : meets) {
                cout << "Meeting " << m.id << " "
                 << "->" << " " << "Room " << m.room << " "
                 << "[" << m.start << "," << m.end << "]" << "\n";
                }
        }

        else if (query == "rooms") {
            cout << myans << "\n";
        }

        else if (query == "mostused") {
            int x = 1; int idk = 1;
            for (int i=1; i<100001; i++) {
                if (x < roomdata[i]) {
                    idk = i;
                    x = roomdata[i];
                }
            }
            cout << idk << "\n";
        }

        else if (query == "longest") {
            cout << longidmeet << "\n";
        }

        else {
            // query is find
            int t; cin >> t;
            int bruh = 0;
            for (auto x : meets) {
                if (x.start <= t && t < x.end) {
                    cout << x.id << " ";
                    bruh++;
                }
                // cout << "\n";    vector<int>roomdata(100001, 0);
            }
            if (bruh == 0)
                cout << "None";
            cout << "\n";
        }
    }
    return 0;
}
