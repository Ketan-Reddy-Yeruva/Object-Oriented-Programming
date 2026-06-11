#include <bits/stdc++.h>
using namespace std;

class Matrix {
public :

    Matrix(int r, int c, int**matrix) {
        rows = r;
        columns = c;
        mat = matrix;
    }


    int trace() {
        if (rows!=columns)
            return -1;
        else {
            int ans = 0;
            for (int i=0; i<rows; i++) {
                // for (int j=0; j<columns; j++) {
                    ans = ans + mat[i][i];
                // }
            }
            return ans;
        }
    };

    bool checkTriangular() {
        if (rows!=columns)
            return false;

        bool flagupper = true;
        bool flaglower = true;
        for (int i=0; i<rows; i++) {
            for (int j=i+1; j<columns; j++) {
                if (mat[i][j]!=0) {
                    flagupper = false;
                    break;
                }
            }
            if (flagupper!=true)
                break;
        }

        for (int i=0; i<rows; i++) {
            for (int j=0; j<i; j++) {
                if (mat[i][j]!=0) {
                    flaglower = false;
                    break;
                }                
            }
            if (flaglower!=true)
                break;
        }

        return (flaglower||flagupper);

    };

    void rotate90() {
        int n=rows;
        // if (rows%2!=0)
        //     n--;
        if (rows) {
            for (int i=0; i<=((rows-2)/2); i++) {
                for (int j=0; j<=((columns-1)/2); j++) {
                    // to rotate (i,j), (i,2k+1-j), 
                    // if (i!= )
                    int temp = mat[i][j];
                    // mat[i][j] = mat[j][n-1-i] ;
                    // mat[j][n-1-i] = mat[n-1-i][n-1-j];
                    // mat[n-1-i][n-1-j] = mat[n-1-j][i];
                    // mat[n-1-j][i] = temp;

                    mat[i][j] = mat[n-1-j][i];
                    mat[n-1-j][i] = mat[n-1-i][n-1-j];
                    mat[n-1-i][n-1-j] = mat[j][n-1-i];
                    mat[j][n-1-i] = temp;
                }
            }
        }
        print();
    };

    void print() {
        for (int i=0; i<rows; i++) {
            for (int j=0; j<columns; j++) {
                cout << mat[i][j];
                if (j!=columns-1)
                    cout << " ";
            }
            cout << "\n";
        }
        cout << "\n";
        return ;
    }

private :
    int rows;
    int columns;
    int** mat;
};

int main(){
    int r, c;
    cin >> r >> c;

    int **mymat = new int*[r];
    for (int i=0; i<r; i++) {
        mymat[i] = new int[c];
    }

    for (int i=0; i<r; i++) {
        for (int j=0; j<c; j++) {
            cin >> mymat[i][j];
        }
    }
    Matrix thematrix(r, c, mymat);
    int q; cin >> q;
    while(q--) {
        int id; cin >> id;
        if (id==1)
            cout << thematrix.trace() << "\n";
        else if (id==2) {
            if(thematrix.checkTriangular())
                cout << "true" << "\n";
            else    
                cout << "false" << "\n";
        }
        else {
            thematrix.rotate90();
            //thematrix.print();
        }
    }

    return 0;
}
