#include <iostream>
#include <vector>
#include <ranges>  // 需要 C++20

using namespace std;

int main() {
    // 1. 创建一些数据
    vector<int> numbers = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    
    cout << "原始数据: ";
    for (int n : numbers) cout << n << " ";
    cout << endl;

    auto even_numbers=numbers | std::views::filter([](int n){
        return n % 2 ==0;
    }) | std::views::transform([](int n) {return n * n;});

    // 注意：even_numbers 不是一个新 vector！
    // 它只是一个"视图"，能看到 numbers 中的偶数
    cout << "偶数: ";
    for (int n : even_numbers) cout << n << " ";
    cout << endl;

    return 0;
}