// Use std::unique_lock to avoid scrambled output
// Find out what happens when an exception is thrown
#include <iostream>
#include <mutex>
#include <thread>
#include <chrono>
#include <string>

using namespace std;

mutex print_mutex;

void task(std::string str)
{
	for (int i = 0; i < 5; ++i) {
		// Create an std::unique_lock object
		// This calls print_mutex.lock()
        unique_lock<mutex> uniLock(print_mutex);

		try {
			// Start of critical section
			cout << str[0] << str[1] << str[2] << endl;

			// Throw an exception
				throw exception();
			// End of critical section

			// Unlock the mutex
			uniLock.unlock();

			this_thread::sleep_for(50ms);
		} // Calls ~std::unique_lock
		catch (exception& e) {
			cout << "Exception caught: " << e.what() << '\n';
		}
	}
}

int main()
{
	thread thr1(task, "abc");
	thread thr2(task, "def");
	thread thr3(task, "xyz");

	thr1.join(); thr2.join(); thr3.join();
}