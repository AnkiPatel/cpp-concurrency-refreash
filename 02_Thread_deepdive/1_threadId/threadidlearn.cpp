#include <iostream> 
#include <thread> 

using namespace std; 

// Task function
// Displays the thread's ID
void hello() {
	cout << "Hello from thread with ID " << this_thread::get_id() << '\n';
}

int main() {
    cout << "test starts: " << endl;

    // Display the main thread's ID
	cout << "Main thread has ID " << this_thread::get_id() << '\n';
	
	// Create an std::thread object
	thread thr(hello);
	
	// Display the child thread's ID
	cout << "Hello thread has ID " << thr.get_id() << '\n';
	
	// Wait for the thread to complete
	thr.join();
	
	// Display the child thread's ID again
	cout << "Hello thread now has ID " << thr.get_id() << '\n';

    return 0; 
}