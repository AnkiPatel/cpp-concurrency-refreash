#include <iostream> 
#include <thread> 
#include <string>

using namespace std; 

int main() {
    cout << "test starts: " << endl;

    string msgTex = "Printing time: ";

    int loopTime = 7;
    int val = 1; 

    cout << "msgTex before thread execution: " <<  msgTex << endl;;

    /**
     * Just to learn: we will pass msgTex as local variable on which we will see the result,
     * loop time and val will be passing argument to lambda function. 
     */

    thread t1([&msgTex](int loop, int val) {
        int sum {0};
        for(int i{0}; i<loop; i++) {
            cout << "loop : " << i << endl;
            sum += val;
        }
        msgTex = msgTex + to_string(sum); 
    }  , loopTime, val);

    t1.join();

    cout << "Thread has effect on msgTex: " << msgTex;

    return 0; 
}