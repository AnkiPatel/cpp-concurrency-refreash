// Use std::unique_lock to avoid scrambled output
#include <iostream>
#include <mutex>
#include <thread>
#include <chrono>
#include <string>

using namespace std;

mutex print_mutex;


void strPrintTask(string str) {
    for(int i{0}; i<5; i++) {
       unique_lock<mutex> uniPrintLock(print_mutex); //// This calls print_mutex.lock()
       // Start of critical section
       std::cout << str[0] << str[1] << str[2] << std::endl;
	   // End of critical section
		
        // Unlock the mutex
        uniPrintLock.unlock();

        std::this_thread::sleep_for(50ms);

    }// Calls ~std::unique_lock
}


void task(std::string str)
{
    for (int i = 0; i < 5; ++i) {
		// Create an std::unique_lock object
        // This calls print_mutex.lock()
        std::unique_lock<mutex> uniq_lck(print_mutex);
		
		// Start of critical section
        std::cout << str[0] << str[1] << str[2] << std::endl;
		// End of critical section
		
		// Unlock the mutex
		uniq_lck.unlock();

        std::this_thread::sleep_for(50ms);
    } // Calls ~std::unique_lock
}

int main()
{
	std::thread thr1(strPrintTask, "abc");
	std::thread thr2(strPrintTask, "def");
	std::thread thr3(strPrintTask, "xyz");
	
	thr1.join(); thr2.join(); thr3.join();
}