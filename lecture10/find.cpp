#include<iostream>
#include<vector>
#include<list>
#include<string>
using namespace std;

template <typename Iterator,typename T>

Iterator myFind(Iterator first,Iterator last,const T& value){
    for(;first != last;++first){
        if(*first == value){
            return first;
        }
    }
    return last; //没有找到
}

template <typename Container, typename T>
auto find(const Container& c, const T& value){
    for (auto it =c.begin();it != c.end();++it){
        if (*it == value) return it;
    }
    return c.end();
}

int main() {
    // ========== 示例 1：vector<int> ==========
    cout << "=== 示例 1：vector<int> ===" << endl;
    vector<int> v { 106, 111, 42, 112 };
    
    // 打印原始 vector
    cout << "原始 v: ";
    for (int x : v) cout << x << " ";
    cout << endl;
    
    // 查找 42
    auto it = myFind(v.begin(), v.end(), 42);
    
    // 检查是否找到了
    if (it != v.end()) {
        
        cout << "找到 42，位置在索引: " << (it - v.begin()) << endl;
    }

    vector<string> trail={"hello","jack","mini","your","hhlo","fff","hhh"};
    auto it2 = find(trail,"fff");
    cout << "*it2: " << *it2 << endl;
    cout << "index: " << (it2 - trail.begin()) << endl;

    return 0;
}