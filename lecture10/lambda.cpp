#include<iostream>
#include<vector>
#include<algorithm>
#include<string>
using namespace std;

int main(){
    auto greet=[](){
        cout << "hello,world" << endl;
    };
    greet();
    int x=100,y=56;
    auto byref=[&](){
        cout << "引用捕获：x,y= " << x << ", " << y << endl;
        return x+y;
    };

    cout << byref()  << endl;

    return 0;
}