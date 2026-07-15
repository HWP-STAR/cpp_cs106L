#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

const std::string COURSES_OFFERED_PATH = "student_output/courses_offered.csv";
const std::string COURSES_NOT_OFFERED_PATH = "student_output/courses_not_offered.csv";

/**
 * Represents a course a student can take in ExploreCourses.
 * You must fill in the types of the fields in this struct.
 * Hint: Remember what types C++ streams work with?!
 */
struct Course {
  std::string title;
  int number_of_units;
  std::string quarter;
};


#include "utils.cpp"

/**
 * This function writes the courses NOT offered to the file
 * "student_output/courses_not_offered.csv".
 *
 * This function is ALWAYS called after the `write_courses_offered` function.
 * `unlisted_courses` will trivially contain classes that are not offered
 * since you delete offered classes from `all_courses` in the
 * `write_courses_offered` function.
 *
 * HINT: This should be VERY similar to `write_courses_offered`
 *
 * @param unlisted_courses A vector of courses that are not offered.
 */
void write_courses_not_offered(std::vector<Course>& unlisted_courses) {
  /* (STUDENT TODO) Your code goes here... */
  std::ofstream not_offered_file(COURSES_NOT_OFFERED_PATH);
   // 2. 检查文件是否成功打开
  if (!not_offered_file.is_open()) {
    std::cerr << "Error: Could not open file " << COURSES_NOT_OFFERED_PATH << std::endl;
    return;
  }
  // 3. 写入CSV头部
  not_offered_file << "Title,Number of Units,Quarter" << std::endl;
  
  // 4. 遍历所有未开设的课程并写入文件
  for (const Course& course : unlisted_courses) {
    not_offered_file << course.title << "," 
                     << course.number_of_units << ","
                     << course.quarter << std::endl;
  }

  not_offered_file.close();

}


/**
 * 测试函数1：测试基本的写入功能
 * 
 * 测试步骤：
 * 1. 创建一个包含未开设课程的向量（quarter 为空字符串）
 * 2. 调用 write_courses_not_offered 函数
 * 3. 验证生成的文件是否正确
 */
void test_write_courses_not_offered_basic() {
    std::cout << "========================================" << std::endl;
    std::cout << "测试1：基本写入功能测试" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
    
    // 1. 准备测试数据：未开设的课程（quarter 为空字符串）
    std::vector<Course> unlisted_courses;
    
    // 创建未开设课程，quarter 为空表示未开设
    Course course1;
    course1.title = "Advanced Physics";
    course1.number_of_units = 4;
    course1.quarter = "";  // 空字符串表示未开设
    unlisted_courses.push_back(course1);
    
    Course course2;
    course2.title = "Modern Poetry";
    course2.number_of_units = 3;
    course2.quarter = "";  // 空字符串表示未开设
    unlisted_courses.push_back(course2);
    
    Course course3;
    course3.title = "Computer Architecture";
    course3.number_of_units = 5;
    course3.quarter = "";  // 空字符串表示未开设
    unlisted_courses.push_back(course3);
    
    // 显示测试数据
    std::cout << "准备写入 " << unlisted_courses.size() << " 门未开设课程：" << std::endl;
    for (size_t i = 0; i < unlisted_courses.size(); i++) {
        std::cout << "  " << (i + 1) << ". " << unlisted_courses[i].title 
                  << " (" << unlisted_courses[i].number_of_units << " units, quarter: null)" << std::endl;
    }
    std::cout << std::endl;
    
    //调用
    std::cout << "调用函数" << std::endl;
    write_courses_not_offered(unlisted_courses);
    std::cout << "调用完成" << std::endl;
  }

  int main(){
    std::cout << "开始测试" << std::endl;
    test_write_courses_not_offered_basic();
    std::cout << "测试完成"<< std::endl;
    return 0;
  }