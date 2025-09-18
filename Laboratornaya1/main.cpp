#include "employee.h"
#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>
using namespace std;

void printBinaryFile(const string& fileName) {

	ifstream file(fileName, ios::binary);

	if (!file.is_open()) {
		cerr << "Main: Could not open file " << fileName << " for reading." << endl;
		return;
	}
	employee emp;
	cout << "\nContents of binary file '" << fileName << "':" << endl;
	cout << "Num\tName\tHours" << endl;
	while (file.read(reinterpret_cast<char*>(&emp), sizeof(employee))) {
		cout << emp.num << "\t" << emp.name << "\t" << emp.hours << endl;
	}
	file.close();
}

void printTextReport(const string& fileName) {
	ifstream file(fileName);
	if (!file.is_open()) {
		cerr << "Main: Couldn't open report file " << fileName << " for reading." << endl;
		return;
	}
	string line;
	cout << "\nContents of report file '" << fileName << "':" << endl;
	while (getline(file, line)) { 
		cout << line << endl; 
	}
	file.close();
}





int main() {
	setlocale(LC_ALL, "rus");
	string binaryFileName;
	int recordCount;

	cout << "Enter binary file name: ";
	cin >> binaryFileName;
	cout << "Enter number of records: ";
	cin >> recordCount;
 
	string creatorCmdLine = "Creator.exe " + binaryFileName + " " + to_string(recordCount);

	STARTUPINFO siCreator; // Информация о внешнем виде окна (для консоли не важно)
	PROCESS_INFORMATION piCreator; // Сюда система запишет данные о созданном процессе

	ZeroMemory(&siCreator, sizeof(siCreator));
	siCreator.cb = sizeof(siCreator); // Обязательно указываем размер структуры
	ZeroMemory(&piCreator, sizeof(piCreator));

	if (!CreateProcess(NULL, &creatorCmdLine[0], NULL, NULL, FALSE, 0, NULL, NULL, &siCreator, &piCreator)) {

		cerr << "Main: CreateProcess for Creator failed. Error code: "
			<< GetLastError() << endl;
		return 1;
	}

	WaitForSingleObject(piCreator.hProcess, INFINITE);

	CloseHandle(piCreator.hThread);
	CloseHandle(piCreator.hProcess);

	printBinaryFile(binaryFileName);

	string reportFileName;
	double payPerHour;

	cout << "\nEnter report file name: ";
	cin >> reportFileName;
	cout << "Enter pay per hour: ";
	cin >> payPerHour;

	string reporterCmdLine = "Reporter.exe " + binaryFileName + " " + reportFileName + " " + to_string(payPerHour);

	STARTUPINFO siReporter;
	PROCESS_INFORMATION piReporter;
	ZeroMemory(&siReporter, sizeof(siReporter));
	siReporter.cb = sizeof(siReporter);
	ZeroMemory(&piReporter, sizeof(piReporter));

	if (!CreateProcess(NULL, &reporterCmdLine[0],NULL, NULL, FALSE, 0, NULL, NULL, &siReporter, &piReporter)) {
		cerr << "Main: CreateProcess for Reporter failed. Error code: "
			<< GetLastError() << endl;
		return 1;
	}
	WaitForSingleObject(piReporter.hProcess, INFINITE);
	CloseHandle(piReporter.hThread);
	CloseHandle(piReporter.hProcess);

	printTextReport(reportFileName);



	cout << "\nMain: All operations completed successfully." << endl;
	return 0;




}
