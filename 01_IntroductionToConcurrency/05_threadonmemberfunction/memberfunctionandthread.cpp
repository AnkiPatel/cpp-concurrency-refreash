#include <iostream> 
#include <thread> 

using namespace std; 

class Greeter {
    public:
     void hello_english() {
        cout << "hello programmer" << endl;
     }
};

int main() {
    cout << "test starts: " << endl;

    //step 1: Create an object of the class
    Greeter gr; 

    //step 2: Create an std::thread object
	//step 3: Pass a pointer to the member function and a pointer to the object to call it on
    thread t1(&Greeter::hello_english, gr);
    t1.join();

    return 0; 
}