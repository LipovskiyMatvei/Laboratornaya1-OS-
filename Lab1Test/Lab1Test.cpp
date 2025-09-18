
#include "gtest/gtest.h" 
#include "employee.h"    
#include <fstream>
#include <iostream>
using namespace std;

TEST(EmployeeTest, HasCorrectSize) {
    
    EXPECT_EQ(sizeof(employee), 24); 
}


TEST(CreatorTest, WritesDataToFile) {
   
    const string test_filename = "test.bin";
    const int test_record_count = 2;

    
    system("Creator.exe test.bin 2");

    
    ifstream file(test_filename, ios::binary);
    ASSERT_TRUE(file.is_open());

    employee emp;
    int records_read = 0;

    
    while (file.read(reinterpret_cast<char*>(&emp), sizeof(employee))) {
        records_read++;
        
        EXPECT_GT(emp.num, 0); 
        EXPECT_GT(strlen(emp.name), 0); 
        EXPECT_GE(emp.hours, 0.0);
    }

    EXPECT_EQ(records_read, test_record_count); 

    file.close();
    
    remove(test_filename.c_str());

}

TEST(ReporterTest, GeneratesReportFromFile) {
    const string test_filename = "test_report.bin";
    const string report_filename = "test_report.txt";
    const double pay_per_hour = 150.5;

    
    ofstream test_file(test_filename, ios::binary);
    employee emp = { 1, "Test", 10.5 };
    test_file.write(reinterpret_cast<const char*>(&emp), sizeof(employee));
    test_file.close();

   
    string command = "Reporter.exe " + test_filename + " " + report_filename + " " + to_string(pay_per_hour);
    int result = system(command.c_str());
    EXPECT_EQ(result, 0);
    

    ifstream report_file(report_filename);
    EXPECT_TRUE(report_file.is_open());

    
    report_file.close();

    
    remove(test_filename.c_str());
    remove(report_filename.c_str());
}