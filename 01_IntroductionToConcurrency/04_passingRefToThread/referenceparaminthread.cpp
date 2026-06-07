#include <iostream> 
#include <thread> 
#include <string>

using namespace std; 


void afunction(string &str) {
   
    str += " done";
    cout << "\t in afunction: " << str << endl;
}


void bfunction(string &str) {
    str += " with check";
    cout << "\t in bfunction: " << str << endl;
}

// use fo passing rvalue
void cfunction(string &&str) {
    str += " with check on reference";
    cout << "\t in cfunction: " << str << endl;
}



int main() {
    string s1 {"task"};

    string s2{"ops: "};

    string moveableStr("content here: ");

    //NOTE: two threads are in sequence here.. just to understand ways of passing reference to threads as arguments
    // use of reference wrapper

    cout << "Before passing to thread s1: " << s1 <<endl;
    // Way to pass a variable as reference 
    thread t1(afunction, ref(s1)); 
    //wait for thread t1 to complete
    t1.join();
    cout << "After thread execution: value of s1: " << s1 << endl;


    //Following way will give the error, "std::thread arguments must be invocable after conversion to rvalues"
    /* thread t2(bfunction, s2); 
    t2.join(); */


    cout << "Before passing to thread s2: " << s2 <<endl;
    thread t3(cfunction, s2); 
    t3.join();
    cout << "After thread execution: value of s2: " << s2 << endl;



    cout << "Before passing to thread moveableStr: " << moveableStr <<endl;
    thread t4(cfunction, move(moveableStr)); 
    t4.join();
    cout << "After thread execution: value of moveableStr: " << moveableStr << endl; // it will be null
    cout << (moveableStr.empty() ? "yes" : "no") << endl;
    


    return 0; 
}

/**
 * OP:
 * ----
Before passing to thread s1: task
         in afunction: task done
After thread execution: value of s1: task done
Before passing to thread s2: ops: 
         in cfunction: ops:  with check on reference
After thread execution: value of s2: ops: 
Before passing to thread moveableStr: content here: 
         in cfunction: content here:  with check on reference
After thread execution: value of moveableStr: 
yes
 */