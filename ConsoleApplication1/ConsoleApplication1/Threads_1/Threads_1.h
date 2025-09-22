#pragma once

#include <iostream>
#include <thread>
#include <string>
#include <chrono>

#pragma region Declarations

std::chrono::system_clock::time_point startDate;

void PrintElapsedTime(std::chrono::system_clock::time_point start, std::chrono::system_clock::time_point end, std::string threadName) {
	std::chrono::duration<double> duration = end - start;
	std::cout << "Elapsed time on " << threadName << ": " << duration.count() << std::endl;
}

void Count(unsigned long long maxCounter, std::string threadName) {
	for (int i = 0; i < maxCounter; i++)
	{

	}
	std::chrono::system_clock::time_point endDate = std::chrono::system_clock::now();
	PrintElapsedTime(startDate, endDate, threadName);
}

void Ex01() {
	unsigned long long var = 1111111111111111;
	std::thread* Counter1 = new std::thread(Count, var, "1");
	std::thread* Counter2 = new std::thread(Count, var, "2");
	std::thread* Counter3 = new std::thread(Count, var, "3");

	Counter1->join();
	Counter2->join();
	Counter3->join();
};
void Ex02() {};
void Ex03() {};
void Ex04() {};
void Ex05() {};
void Ex06() {};
void Ex07() {};

#pragma endregion

void T1Test() {
	int a = 1;
	startDate = std::chrono::system_clock::now();
	switch (a)
	{
	case 1:
		Ex01();
		break;
	case 2:
		Ex02();
		break;
	case 3:
		Ex03();
		break;
	case 4:
		Ex04();
		break;
	case 5:
		Ex05();
		break;
	case 6:
		Ex06();
		break;
	case 7:
		Ex07();
		break;
	default:
		break;
	}

	std::cout << "Example used: " << a << std::endl;
	std::string text = "";
	std::getline(std::cin, text);
}
