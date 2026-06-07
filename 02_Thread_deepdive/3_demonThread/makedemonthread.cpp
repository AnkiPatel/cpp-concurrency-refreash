#include <iostream> 
#include <thread> 

using namespace std; 


void taskFunction() {
    for(int i{0}; i<5; i++) {
        //sleeping for 200 miliseconds
        this_thread::sleep_for(200ms);
        cout << i << " th time" << endl;
    }
}

int main() {
    cout << "test starts: " << endl;

    thread t1(taskFunction);

    t1.detach(); // Making t1 as demon thread

    cout << "Work done in main" << endl;

    return 0; 
}