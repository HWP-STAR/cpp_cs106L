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
 * This function has TWO requirements.
 *
 * 1) Write the courses that are offered to the file
 * "student_output/courses_offered.csv"
 *
 * 2) Delete the courses that are offered from the `all_courses` vector.
 * IMPORTANT: do this after you write out to the file!
 *
 * HINTS:
 * 1) Keep track of the classes that you need to delete!
 * 2) Use the delete_elem_from_vector function we give you!
 * 3) Remember to write the CSV column headers at the beginning of the output!
 *    See courses.csv for reference.
 *
 * @param all_courses A vector of all courses gotten by calling `parse_csv`.
 *                    This vector will be modified by removing all offered courses.
 */
void write_courses_offered(std::vector<Course>& all_courses) {
  /* (STUDENT TODO) Your code goes here... */
  std::ofstream offered_file(COURSES_OFFERED_PATH);
  // 2. 检查文件是否成功打开
  if (!offered_file.is_open()) {
    std::cerr << "Error: Could not open file " << COURSES_OFFERED_PATH << std::endl;
    return;
  }
   //header
   offered_file << "Title,Number of Units,Quarter" << std::endl;
  // 4. 创建一个向量来存储需要删除的课程索引
  std::vector<int> indices_to_delete;

   //遍历
   for (int i=0;i< all_courses.size();i++){
    const Course& course = all_courses[i];

    bool is_offered = !course.quarter.empty() ;
    if (is_offered){
      offered_file << course.title << ","
      << course.number_of_units << ","
      << course.quarter << std::endl;

      //记录删除的index
      indices_to_delete.push_back(i);
    }
   }
   offered_file.close();
   //删除课程(从后向前)
   for (int i = indices_to_delete.size()-1;i>=0;i--){
    delete_elem_from_vector(all_courses,all_courses[indices_to_delete[i]]);
   }
}


/**
 * 测试函数1：测试基本的写入和删除功能
 * 
 * 测试步骤：
 * 1. 创建一个包含多种课程的向量（有的开设，有的未开设）
 * 2. 调用 write_courses_offered 函数
 * 3. 验证文件是否正确写入
 * 4. 验证原向量是否正确删除了已开设课程
 */
void test_write_courses_offered_basic() {
    std::cout << "========================================" << std::endl;
    std::cout << "测试1：基本功能测试" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
    
    // 1. 准备测试数据：混合开设和未开设的课程
    std::vector<Course> all_courses;
    
    // 添加已开设课程（quarter 不为空）
    Course course1 = {"Introduction to Programming", 4, "Fall"};
    Course course2 = {"Data Structures", 5, "Winter"};
    Course course3 = {"Algorithms", 3, "Spring"};
    
    // 添加未开设课程（quarter 为空字符串，表示 null/未开设）
    Course course4 = {"Advanced Physics", 4, ""};      // quarter 为空
    Course course5 = {"Modern Poetry", 3, ""};          // quarter 为空
    Course course6 = {"Computer Architecture", 5, ""};  // quarter 为空
    
    all_courses.push_back(course1);
    all_courses.push_back(course2);
    all_courses.push_back(course3);
    all_courses.push_back(course4);
    all_courses.push_back(course5);
    all_courses.push_back(course6);
    
    std::cout << "初始课程总数: " << all_courses.size() << std::endl;
    std::cout << "  - 已开设课程（quarter != \"\"）: 3 门" << std::endl;
    std::cout << "    * " << course1.title << " (" << course1.quarter << ")" << std::endl;
    std::cout << "    * " << course2.title << " (" << course2.quarter << ")" << std::endl;
    std::cout << "    * " << course3.title << " (" << course3.quarter << ")" << std::endl;
    std::cout << "  - 未开设课程（quarter == \"\"）: 3 门" << std::endl;
    std::cout << "    * " << course4.title << " (null)" << std::endl;
    std::cout << "    * " << course5.title << " (null)" << std::endl;
    std::cout << "    * " << course6.title << " (null)" << std::endl;
    std::cout << std::endl;
    // 调用
    std::cout << "using write_courses_offered .."<< std::endl;
    write_courses_offered(all_courses);
    std::cout << "调用完成" << std::endl;
}

int main(){
    std::cout << "开始测试"<< std::endl;
    test_write_courses_offered_basic();
    return 0;
}