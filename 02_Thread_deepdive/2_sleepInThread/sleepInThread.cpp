#include <iostream> 
#include <thread> 

using namespace std; 


void taskFunction() {
    for(int i{0}; i<5; i++) {
        //sleeping for 20 miliseconds
        this_thread::sleep_for(20ms);
        cout << i << " th time" << endl;
    }
}

int main() {
    cout << "test starts: " << endl;

    thread t1(taskFunction);
    t1.join();

    return 0; 
}