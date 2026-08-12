#include <iostream>
#include<string>
using namespace std;

class Person{
    public:
    string name;
    int age;
    void sayHello(){
        cout << "hello,I am " << name << " ,this year is " << age << " old" << endl;
    }
};

class Student{
    private:
    string name;
    int age;

    public:
    Student(string n,int a){
        name=n;
        age=a;
    }
    void introduce(){
        cout << "My name is " << name << ", I am " << age << " year`s old." << endl;

    }
};

int main() {
    // 创建一个 Person 对象（实例化）
    Person p;

    // 给对象的成员变量赋值
    p.name = "小明";
    p.age = 18;

    // 调用对象的成员函数
    p.sayHello();

    Student s("jack",16); // 构造函数(必须和类名完全一样)，自动调用
    s.introduce();

    return 0;
}