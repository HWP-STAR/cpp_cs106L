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
 * This function should populate the `courses` vector with structs of type
 * `Course`. We want to create these structs with the records in the courses.csv
 * file, where each line is a record!
 *
 * Hints:
 * 1) Take a look at the split function we provide in utils.cpp
 * 2) Each LINE is a record! *this is important, so we're saying it again :>)*
 * 3) The first line in the CSV defines the column names, so you can ignore it!
 *
 * @param filename The name of the file to parse.
 * @param courses  A vector of courses to populate.
 */
void parse_csv(std::string filename, std::vector<Course>& courses) {
  /* (STUDENT TODO) Your code goes here... */
  //打开文件
  std::ifstream file(filename);
  //是否成功打开
  if (!file.is_open()){
    std::cout << "Error:could not open file: " << filename << std::endl;
    return ;
  }
  // 3. 读取并跳过第一行（列名行）
  std::string header;
  if (!getline(file, header)) {
    std::cerr << "Error: File is empty" << std::endl;
    file.close();
    return;
  }

  //逐行读取
  std::string line;
  while(getline(file,line)){
    if (line.empty()){
      continue;
    }
    // split 分割当前line
    std::vector<std::string> fields= split(line,',');

      // 6. 检查字段数量（至少需要3个字段：标题、学分、学期）
    if (fields.size() < 3) {
      std::cerr << "Warning: Line has insufficient fields: " << line << std::endl;
      continue;
    }
    Course course;
    course.title = fields[0];           // 第一列：课程标题
    course.number_of_units = std::stoi(fields[1]);  // 第二列：学分数
    course.quarter = fields[2];         // 第三列：学期

    //添加向量
    courses.push_back(course);
  }
  file.close();
}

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

    bool is_offered = (course.quarter !="null") ;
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

int main(){
    std::vector<Course> courses;
    parse_csv("courses.csv",courses);

    write_courses_offered(courses);
    write_courses_not_offered(courses);
    std::cout << "完成" << std::endl;

    return 0;
}