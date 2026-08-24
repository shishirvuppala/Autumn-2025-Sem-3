// #include<bits/stdc++.h>
#include<iostream>
#include<vector>
#include<set>
#include<algorithm>
#include<math.h>
#include<map>
#include<iomanip>
#include<ctime>

using namespace std;
#define ll long long
#define rp(n) for(ll i=0;i<n;i++)
#define rp2(n) for(ll j=0;j<n;j++)
int test=1;
int main(int argc, char** argv){
    srand(time(0));
    ll count;
    if(argc == 2){
        count = atoi(argv[1]);
    }
    else{
        count = 1e4;
    }
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    while(test--){
        for(int i=0;i<count;i++){
            ll turn = rand()%3;
            ll num = rand()%count+1;
            if(turn == 0){
                cout << "INSERT "<< num<<endl;
            }
            else if(turn == 1){
                cout << "SEARCH "<< num<<endl;
            }
            else{
                cout << "REMOVE "<< num<<endl;
            }
        }
        cout << "QUIT"<<endl;
    }
}