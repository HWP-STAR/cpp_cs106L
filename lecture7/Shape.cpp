#include <iostream>
#include "Shape.h"  // 包含我们定义的图形类

int main() {
    std::cout << "========== 创建图形对象 ==========" << std::endl;
    
    // 使用父类指针指向子类对象（多态的核心）
    Shape* shape1 = new Circle(5.0);      // 圆形，半径5
    Shape* shape2 = new Rectangle(4.0, 6.0); // 矩形，宽4高6
    
    std::cout << "\n========== 调用多态函数 ==========" << std::endl;
    
    // 多态调用：根据实际对象类型调用对应的函数
    std::cout << "图形1的面积: " << shape1->area() << std::endl;
    std::cout << "图形2的面积: " << shape2->area() << std::endl;
    
    std::cout << "\n========== 调用虚函数 ==========" << std::endl;
    
    shape1->printInfo();  // 调用 Circle::printInfo()
    shape2->printInfo();  // 调用 Rectangle::printInfo()
    
    std::cout << "\n========== 使用子类特有方法 ==========" << std::endl;
    
    // 如果需要使用子类特有方法，需要向下转型
    Circle* circle = dynamic_cast<Circle*>(shape1);
    if (circle) {
        std::cout << "圆形的半径是: " << circle->getRadius() << std::endl;
    }
    
    Rectangle* rect = dynamic_cast<Rectangle*>(shape2);
    if (rect) {
        std::cout << "矩形的尺寸: " << rect->getWidth() 
                  << " x " << rect->getHeight() << std::endl;
    }
    
    std::cout << "\n========== 清理内存 ==========" << std::endl;
    
    // 重要：通过父类指针删除子类对象
    // 由于父类有虚析构函数，会正确调用子类的析构函数
    delete shape1;
    delete shape2;
    
    std::cout << "\n========== 栈上对象示例 ==========" << std::endl;
    
    // 也可以在栈上创建对象（不需要手动delete）
    Circle circle2(3.0);
    Rectangle rect2(2.0, 8.0);
    
    circle2.printInfo();
    rect2.printInfo();
    
    return 0;
}