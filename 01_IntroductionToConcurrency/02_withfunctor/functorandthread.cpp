#include <iostream> 
#include <thread> 

using namespace std; 

struct PrintDoubleIntVal {

    void operator()(int x) {
        cout << (2*x) << endl;
    }
};



int main() {

    PrintDoubleIntVal functor;

    cout << "test starts: " << endl;

    thread t1(functor, 5); 
    
    t1.join();

    return 0; 
}