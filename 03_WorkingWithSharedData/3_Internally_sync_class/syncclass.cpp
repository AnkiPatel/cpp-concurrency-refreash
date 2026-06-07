#include <iostream> 
#include <thread> 
#include <mutex>
#include <vector>

using namespace std; 

class SVector {
    mutex sv_mutex;
    vector<int> data{};

public: 
    void pushBack(const int& elm) {
        sv_mutex.lock();
        data.push_back(elm);
        sv_mutex.unlock();
    }

    void printElements() {
        sv_mutex.lock();
        for(int i=0; i<data.size(); i++) {
            cout << data.at(i) << " ";
        }
        cout << endl;
        sv_mutex.unlock();
    }
};

void opOnVector(SVector& svec, int startNum) {
    for(int i{startNum}; i<(startNum+5); i++) {
        svec.pushBack(i); 
    }
    this_thread::sleep_for(200ms);
    svec.printElements();
};

int main() {
    cout << "test starts: " << endl;

    SVector container{};

    thread t1(opOnVector, ref(container), 10);
    thread t2(opOnVector, ref(container), 30);
    thread t3(opOnVector, ref(container), 60);

    t1.join();
    t2.join();
    t3.join();

    return 0; 
}