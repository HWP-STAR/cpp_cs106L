#ifndef SHAPE_H   // 防止头文件被重复包含
#define SHAPE_H

#include <iostream>

// ==================== 抽象基类：图形 ====================
class Shape {
public:
    // 纯虚函数：计算面积
    // virtual   -> 支持多态
    // =0       -> 纯虚函数，子类必须实现
    // const    -> 不修改成员变量
    virtual double area() const = 0;
    
    // 虚析构函数（重要！）
    // 当通过父类指针删除子类对象时，确保正确调用子类析构函数
    virtual ~Shape() {
        std::cout << "Shape 析构函数被调用" << std::endl;
    }
    
    // 普通虚函数：打印信息（子类可选择重写）
    virtual void printInfo() const {
        std::cout << "这是一个图形" << std::endl;
    }
};

// ==================== 派生类：圆形 ====================
class Circle : public Shape {
private:
    double _radius;  // 半径

public:
    // 构造函数：使用初始化列表
    // 参数：radius - 圆的半径
    Circle(double radius) : _radius{radius} {
        std::cout << "Circle 构造函数被调用，半径 = " << _radius << std::endl;
    }
    
    // 重写父类的纯虚函数
    // override 关键字：明确表示重写父类函数（C++11特性）
    double area() const override {
        return 3.14159 * _radius * _radius;
    }
    
    // 重写父类的虚函数
    void printInfo() const override {
        std::cout << "圆形：半径 = " << _radius 
                  << "，面积 = " << area() << std::endl;
    }
    
    // 析构函数
    ~Circle() override {
        std::cout << "Circle 析构函数被调用" << std::endl;
    }
    
    // 圆形特有的方法：获取半径
    double getRadius() const {
        return _radius;
    }
};

// ==================== 派生类：矩形 ====================
class Rectangle : public Shape {
private:
    double _width;   // 宽度
    double _height;  // 高度

public:
    // 构造函数：使用初始化列表
    // 参数：width - 宽度，height - 高度
    Rectangle(double width, double height) 
        : _width{width}, _height{height} {
        std::cout << "Rectangle 构造函数被调用，宽 = " 
                  << _width << "，高 = " << _height << std::endl;
    }
    
    // 重写父类的纯虚函数
    double area() const override {
        return _width * _height;
    }
    
    // 重写父类的虚函数
    void printInfo() const override {
        std::cout << "矩形：宽 = " << _width 
                  << "，高 = " << _height
                  << "，面积 = " << area() << std::endl;
    }
    
    // 析构函数
    ~Rectangle() override {
        std::cout << "Rectangle 析构函数被调用" << std::endl;
    }
    
    // 矩形特有的方法：获取宽高
    double getWidth() const { return _width; }
    double getHeight() const { return _height; }
};

#endif // SHAPE_H