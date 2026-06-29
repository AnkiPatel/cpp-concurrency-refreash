

#include <iostream>
#include <mutex>
#include <condition_variable> 
#include <queue>
#include <thread>

using namespace std;

mutex buff_mutex; 

condition_variable bufcondition; 

queue<string> buffer;

const int SIZE_BUFFER = 4;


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

    for(int i{0}; i<SIZE_BUFFER; i++) {
        this_thread::sleep_for(200ms); // slow writing
        string elem = to_string(counter) + "th elem";
        cout << "Producer writes:  " << elem <<  endl;
        buffer.push(elem);
        counter++;
    }
    
    bufcondition.notify_all();
}


void consumer() {

    cout << "in consumer thread" << endl;

    unique_lock bufLock(buff_mutex);

    cout << "consumer acquired lock" << endl;

    //Even if there is a single element in buffer, it is eligible for read. consider it is a requirment, nothing like a rule. you can modify as per requiement. 
    while(buffer.size() < SIZE_BUFFER) {
        //wait till single elem can be written
        cout << "Consumer is waiting" << endl;
        bufcondition.wait(bufLock); 
        
    }
    cout << "consumer is ready to read " << endl;
    cout << buffer.size() << endl;
    while(!buffer.empty()) {
        cout << buffer.front() << " ";
        buffer.pop();
    }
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

/**
 OP:
 ----
 in producer thread
Produce acquired lock
Produce ready to write
Producer writes:  0th elem
in consumer thread
Producer writes:  1th elem
Producer writes:  2th elem
Producer writes:  3th elem
consumer acquired lock
consumer is ready to read 
4
0th elem 1th elem 2th elem 3th elem 
 */
