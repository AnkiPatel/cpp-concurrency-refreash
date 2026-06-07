//Problem: exception in critical section, we lose mutex lock,
//and every other thread keep waiting. 

// break the program running with ctrl + c

#include <iostream>
#include <mutex>
#include <thread>
#include <string>

using namespace std;

mutex print_mutex;

void task(string str) {
     try {
        lock_guard task_lock(print_mutex); // create lock_guard object and internally calls print_mutex.lock()
        cout << str[0] << str[1] << str[2] << endl;
        // simulationg execpetion 
        throw exception(); 
        this_thread::sleep_for(100ms);
     }  // Calls ~std::lock_guard
     catch (exception e) {
        cout <<"Exception caught: " << e.what() << endl;
     }
};

int main() {
    
    cout << "test start: " << endl;
    thread t1(task, "abc");
    thread t2(task, "def");
    thread t3(task, "xyz"); 

    t1.join();
    t2.join();
    t3.join();

}

/**
 * OP:
 * ----
test start: 
abc
Exception caught: def
std::exception
xyz
Exception caught: std::exception
Exception caught: std::exception
 */

