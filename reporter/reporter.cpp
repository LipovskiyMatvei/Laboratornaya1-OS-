#include "employee.h"
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

int main(int argc, char* argv[]) {
	if (argc != 4) {
		cerr << "Wrong numbers of arguments.";
		return 1;
	}

	string binaryFileName = argv[1];
	string reportFileName = argv[2];
	double payPerHour = stoi(argv[3]);

	ifstream inFile(binaryFileName, ios::binary);
	if (!inFile.is_open()) {
		cerr << "Couldn't open binary file for reading: " << binaryFileName << endl;
		return 1;
	}

	ofstream outFile(reportFileName);
	if (!outFile.is_open()) {
		std::cerr << "Couldn't open report file for writing: " << reportFileName << endl;
		return 1;
	}

	outFile << "Отчет по файлу " << binaryFileName << endl;
	outFile << "Номер сотрудника\tИмя сотрудника\tЧасы\tЗарплата" << endl;

	employee emp;
	
	while (inFile.read(reinterpret_cast<char*>(&emp), sizeof(employee))) {

		double salary = emp.hours * payPerHour;

		outFile << emp.num << "\t\t\t"
			<< emp.name << "\t\t"
			<< fixed << setprecision(3) << emp.hours << "\t"
			<< salary << endl;
	}
	// 7. ЗАКРЫВАЕМ ФАЙЛЫ
	inFile.close();
	outFile.close();
	cout << "Report file " << reportFileName << " has been generated." << std::endl;
	return 0;
}









	










