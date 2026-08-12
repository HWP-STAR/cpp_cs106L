#include<iostream>
#include<string>
using namespace std;
template <typename T>
T getMax(T a, T b){
    return (a > b) ? a : b;
}

int main() {
    // 使用 int 类型
    int x = 10, y = 20;
    cout << "较大的整数是: " << getMax(x, y) << endl;  // 输出 20
    
    // 使用 double 类型
    double a = 3.14, b = 2.71;
    cout << "较大的浮点数是: " << getMax(a, b) << endl;  // 输出 3.14
    
    // 使用 string 类型
    string s1 = "apple", s2 = "banana"; //string比较 首字母
    cout << "较大的字符串是: " << getMax(s1, s2) << endl;  // 输出 "banana"
    
    // 编译器会根据你传入的参数类型，自动生成对应的函数版本
    // 相当于自动生成了：
    // int getMax(int, int)
    // double getMax(double, double)
    // string getMax(string, string)
    
    return 0;
}