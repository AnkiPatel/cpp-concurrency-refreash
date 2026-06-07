#include <iostream> 
#include <thread>
#include <mutex> 

using namespace std; 

recursive_mutex rmutex;

int sumOfN(int n) {
    
    if(n < 1)
        return 0; 

    lock_guard<recursive_mutex> lgrmutex(rmutex);  // it will call rmutex.lock()

    cout << "dealing with : " << n << endl;
    int retVal = n + sumOfN(n-1);
    // end of critical section 
    return retVal;

}

int main() {
    cout << "test starts: " << endl;

    thread t1(sumOfN, 6); // we are not catching the return value here
    t1.join();

    return 0; 
}