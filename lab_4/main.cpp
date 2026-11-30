#include <iostream>
#include <vector>
#include <array>
#include <cmath>
using namespace std;

vector<int> generate_gold(int x, int y, int takt) {
    array<int, 5> xr={};
    array<int, 5> yr={};

    for (int i =0; i<5; i++){
        xr[i] = x>>(4-i)&1;
        yr[i] = y>>(4-i)&1;
    }

    vector<int> gold;
    for (int i=0; i<takt; i++){
        int br = xr[4] ^ yr[4];
        gold.push_back(br);

        int new_x = xr[3] ^ xr[4];
        int new_y = yr[1] ^ yr[4];

        xr = {new_x, xr[0], xr[1], xr[2], xr[3]};
        yr = {new_y, yr[0], yr[1], yr[2], yr[3]};
    }
    return gold;
}



int main(){
    int x = 9;
    int y = x+7;
    int takt =31;
   
    vector<int> result = generate_gold(x, y, takt);
    vector<int> autocor(31);

    vector<int> result2 = generate_gold(x+1, y-5, takt);

    for (int i=0; i<result.size(); i++){
        autocor[i] = result[i];
    }

    for (int i=0; i<result.size(); i++){
        cout<<result[i]<<" ";
    }
    cout<<endl;


    for (int k=0; k<=takt; k++){
        int same=0;
        int diff=0;
        for (int i=0; i<takt; i++){
            if (result[i] == autocor[i]){
                same++;
            } else {
                diff++;
            }
        }
        double R = double(same-diff)/double(takt);
        cout<<"Shift "<<k<<": R = "<<R<<endl;

        int last = autocor.back();
        autocor.pop_back();
        autocor.insert(autocor.begin(), last);
    }

    int same2 = 0;
    int diff2 = 0;

    for (int i = 0; i < takt; i++) {
        if (result[i] == result2[i]) {
            same2++;
        } else {
            diff2++;
        }
    }
    double R2 = double(same2-diff2)/double(takt);
    cout<<"4n correlation = "<<R2<<endl;
}