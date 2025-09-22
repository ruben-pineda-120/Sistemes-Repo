#pragma once

#include <iostream>
#include <thread>
#include <string>
#include <chrono>
#include <list>
#include <mutex>

#pragma region Declarations

class ThreadTester {
public:
	ThreadTester() {

	}
	~ThreadTester() {

	}
	void Example07() {
		std::thread* testThread = new std::thread(&ThreadTester::testFunction, this, 14ull);
		testThread->join();
	}
private:
	void testFunction(unsigned long long testInt) {
		std::cout << "Number is: " << testInt << std::endl;
	}
};

std::chrono::system_clock::time_point startDate;
std::mutex* consoleMutex;

void PrintElapsedTime(std::chrono::system_clock::time_point start, std::chrono::system_clock::time_point end, std::string threadName) {
	std::chrono::duration<double> duration = end - start;

	consoleMutex->lock();

	std::cout << "Elapsed time on " << threadName << ": " << duration.count() << std::endl;

	consoleMutex->unlock();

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

	Count(var, "0");
};
void Ex02() {
	unsigned long long var = 1111111111111111;
	std::thread* Counter1 = new std::thread(Count, var, "1");

	Counter1->join();

	std::thread* Counter2 = new std::thread(Count, var, "2");
	std::thread* Counter3 = new std::thread(Count, var, "3");

	Counter2->join();
	Counter3->join();

	Count(var, "0");
};
void Ex03() {
	unsigned long long var = 1111111111111111;
	std::thread* Counter1 = new std::thread(Count, var, "1");
	std::thread* Counter2 = new std::thread(Count, var, "2");
	std::thread* Counter3 = new std::thread(Count, var, "3");

	Counter1->detach();
	Counter2->detach();
	Counter3->detach();

	Count(var, "0");
};
void Ex04() {
	std::list<std::thread*>* threads = new std::list<std::thread*>();
	unsigned long long var = 1111111111111111;
	for (int i = 0; i < 3; i++)
	{
		std::thread* counter = new std::thread(Count, var, std::to_string(i + 1));
		threads->push_back(counter);
		counter->join();
	}
	Count(var, "0");
};
void Ex05() {
	std::list<std::thread*>* threads = new std::list<std::thread*>();
	unsigned long long var = 1111111111111111;
	for (int i = 0; i < 3; i++)
	{
		std::thread* counter = new std::thread(Count, var, std::to_string(i + 1));
		threads->push_back(counter);
		counter->detach();
	}
	Count(var, "0");
};
void Ex06() {
	std::list<std::thread*>* threads = new std::list<std::thread*>();
	unsigned int maxThreads = std::thread::hardware_concurrency();
	std::cout << maxThreads << " threads are supported." << std::endl;

	int extraThreads = 0;

	unsigned long long var = 1111111111111111;

	unsigned int totalThreads = maxThreads + extraThreads;

	for (int i = 0; i < totalThreads; i++)
	{
		std::thread* counter = new std::thread(Count, var, std::to_string(i + 1));
		threads->push_back(counter);
	}

	for (std::thread* t : *threads)
	{
		t->join();
	}
};
void Ex07() {
	ThreadTester* threadTester = new ThreadTester();
	threadTester->Example07();
};

#pragma endregion

void T1Test() {
	int a = 3;
	consoleMutex = new std::mutex;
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
