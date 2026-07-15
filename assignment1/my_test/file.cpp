#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main(){
    ifstream inputFile("data.txt");
     // 2. 检查文件是否成功打开
    if (!inputFile.is_open()) {
        std::cerr << "错误：无法打开文件 data.txt" << std::endl;
        return 1;  // 返回错误代码
    }
    string line;
    int lineNumber =1;
    
    while (getline(inputFile,line)){
        cout << "the " << lineNumber << " line 内容是: "<< line << endl;
        lineNumber++;
    }

    inputFile.close();
    cout << "文件读取完成" << endl;
    return 0;
}