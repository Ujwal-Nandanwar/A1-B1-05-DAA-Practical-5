#include <iostream>
#include<vector>
#include<string>

using namespace std;

struct cell{
    int value;
    char dir;
};

vector<vector<struct cell>> LCS (string A,string B){
    int m = A.length(), n=B.length();
    vector<vector<struct cell>> cost(m+1,vector<struct cell>(n+1));
    
    for(int i=0;i<=m;i++){
        for(int j=0;j<=n;j++){
            if(i==0 || j==0){
                cost[i][j].value=0;
                cost[i][j].dir = 'H';
            }else if(A[i-1] == B[j-1] ){
                cost[i][j].value = cost[i-1][j-1].value+1;
                cost[i][j].dir = 'D'; 
            }else if(cost[i-1][j].value >= cost[i][j-1].value){
                cost[i][j].value = cost[i-1][j].value;
                cost[i][j].dir = 'U';
            }else{
                cost[i][j].value = cost[i][j-1].value;
                cost[i][j].dir = 'S';
            }
        }
    }
    
    return cost;
}

void printLCS(string A,int i,int j,vector<vector<struct cell>> cost){
    if(i==0 || j==0)
        return;
        
    if(cost[i][j].dir == 'D'){
        printLCS(A,i-1,j-1,cost);
        cout << A[i-1];
    }else if(cost[i][j].dir == 'U')
        printLCS(A,i-1,j,cost);
    else
        printLCS(A,i,j-1,cost);
}
int main() {
    string X = "AGCCCTAAGGGCTACCTAGCTT";
    string Y = "GACAGCCTACAAGCGTTAGCTTG";
    
    vector<vector<struct cell>> cost = LCS(X,Y);
    
    cout << "The longest common sequence : ";
    printLCS(X,X.length(),Y.length(),cost);
    cout << endl;
    cout << "\nThe length of longest common subsequence : " << cost[X.length()][Y.length()].value << endl;
   
}