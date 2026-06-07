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
        print_mutex.lock();
        cout << str[0] << str[1] << str[2] << endl;
        // simulationg execpetion 
        throw exception(); 
        
        print_mutex.unlock();
        this_thread::sleep_for(100ms);

     } catch (exception& e) {
        cout <<"Exception caught: " << e.what() << endl;
     }
}

int main() {
    
    cout << "test start: " << endl;
    thread t1(task, "abc");
    thread t2(task, "def");
    thread t3(task, "xyz"); 

    t1.join();
    t2.join();
    t3.join();

}

