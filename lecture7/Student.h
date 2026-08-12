#ifndef STUDENT_H
#define STUDENT_H
#include<string>
using namespace std;

class Student{
    private:
    string name;
    int age;
    
    public:
    Student(string n,int a);
    void introduce();
};

#endif