#include <iostream> 
#include <thread> 

using namespace std; 

// Note that it is pass by value
//Very important note: here actully cout (ostream object) is shared among the threads. 
// In this implementation , you might see weired output becuase of "data Race" on std::cout
void taskFunction(int startIndex, int endindex) {
    for(int i{startIndex}; i<endindex; i++) {
        cout << i << " th time" << endl;
    }
}

int main() {
    cout << "test starts: " << endl;

    thread t1(taskFunction, 1, 10);
    thread t2(taskFunction, 21, 28);
    thread t3(taskFunction, 41, 45);
    t1.join();
    t2.join();
    t3.join();

    return 0; 
}

/**
 * OP:
 * ----
test starts: 
1 th time
2 th time
3 th time
4 th time
541 th time
42 th time
43 th time
44 th time
 th time
6 th time
7 th time
8 th time
9 th time
21 th time
22 th time
23 th time
24 th time
25 th time
26 th time
27 th time
 */