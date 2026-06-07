#include <iostream> 
#include <thread> 

using namespace std; 

void simpleFunction(int n) {
    for(int i{0}; i<n; i++)
    {
        cout << "running simple funciton: " << i << endl;
    }
    
}

int main() {
    cout << "test starts: " << endl;

    thread t1(simpleFunction, 6); // 6 is input parameter for simpleFunction
    
    //wait for thread t1 to complete
    t1.join();

    return 0; 
}