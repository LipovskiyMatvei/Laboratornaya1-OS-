#include "employee.h"
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
using namespace std;

int main(int argc, char* argv[]) {

	if (argc != 3) {
		cerr << "Wrong number of arguments!";
			return 1;
	}

	string binaryFileName = argv[1];
	int numEmployees = stoi(argv[2]);

	ofstream outFile(binaryFileName, ios::binary);
	if (!outFile.is_open()) {
		cerr << "Couldn't open file for writing: " << binaryFileName << endl;
		return 1;
	}

	employee emp;

	for (int i = 0; i < numEmployees; i++) {

		cout << "Enter employee number: ";
		cin >> emp.num;

		cout << "Enter employee name: ";
		cin >> emp.name;

		cout << "Enter hours worked: ";
		cin >> emp.hours;

		outFile.write(reinterpret_cast<const char*>(&emp), sizeof(employee));
	}
	outFile.close();

	cout << "File " << binaryFileName << " has been created with "
		<< numEmployees << " records." << endl;
	return 0;


 }
