#include "Student.h"
#include<iostream>
using namespace std;

Student::Student(string n,int a){
    name=n;
    age=a;
}
void Student::introduce(){
    cout << "I am " << name << ", this year is " << age << " old."<< endl;
}