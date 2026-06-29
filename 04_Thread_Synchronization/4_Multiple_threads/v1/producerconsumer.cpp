/* 
-> No predicate based condition_variable 
-> Wait is done by producer only 
-> Single producer - consumer thread 
*/ 

#include <iostream>
#include <mutex>
#include <condition_variable> 
#include <queue>
#include <thread>

using namespace std;

mutex buff_mutex; 

condition_variable bufcondition; 

queue<string> buffer;

const int SIZE_BUFFER = 1;


void producer() {

    cout << "in producer thread" << endl;
    static int counter{0};

    unique_lock bufLock(buff_mutex);
    cout << "Produce acquired lock" << endl;
    while(buffer.size() == SIZE_BUFFER) {
        // wait till consumer read the data 
        // producer waiting for consumer to read
        cout << "Produce waiting" << endl;
        bufcondition.wait(bufLock);
    }
    // Now we can add the data in queue 
    cout << "Produce ready to write" << endl;
    this_thread::sleep_for(200ms); // slow writing
    string elem = to_string(counter) + "th elem";
    cout << "Producer writes:  " << elem <<  endl;
    buffer.push(elem);
    counter++;
    bufcondition.notify_all();

}


void consumer() {

    cout << "in consumer thread" << endl;

    unique_lock bufLock(buff_mutex);

    cout << "consumer acquired lock" << endl;

    //Even if there is a single element in buffer, it is eligible for read. consider it is a requirment, nothing like a rule. you can modify as per requiement. 
    if(buffer.size() > 0) {
        cout << "consumer is ready to read " << endl;
        for(int i{0}; i<buffer.size(); i++) {
            cout << buffer.front() << " ";
            buffer.pop();
        }
    }
    //buff_mutex.unlock();
    bufcondition.notify_all();
}

int main() {

    thread prot1(producer);
    this_thread::sleep_for(200ms);
    thread prot2(consumer);

    prot1.join();
    prot2.join();

    return 0;
}
