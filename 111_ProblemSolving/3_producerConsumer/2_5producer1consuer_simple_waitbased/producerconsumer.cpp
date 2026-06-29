/**
 * Policy : 5 producer write one time in the buffer, when consumer get chance, it will read all the elements at once. 
 * 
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

const int SIZE_BUFFER = 5;


void producer() {

    cout << "in producer thread: " << endl;
    static int counter{0};

    unique_lock bufLock(buff_mutex);
    cout << "Produce acquired lock: " << this_thread::get_id() <<  endl;
    while(buffer.size() == SIZE_BUFFER) {
        // wait till consumer read the data 
        // producer waiting for consumer to read
        cout << "Produce waiting" << endl;
        bufcondition.wait(bufLock);
    }
    // Now we can add the data in queue 
    cout << "Produce ready to write" << endl;

    //every time producer produce only 1 element 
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

    cout << "consumer acquired lock: " << this_thread::get_id() <<  endl;

    //Here we will wait till the buffer is fulled by element, produced by producers 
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

    vector<thread*> producers{};

    int noOfProducers = SIZE_BUFFER; 
    for(int i{0}; i<noOfProducers; i++ ) {
        producers.push_back(new thread(producer));
    }

    thread prot2(consumer);

    for(int i{0}; i<noOfProducers; i++ ) {
        producers.at(i)->join();
    }
    prot2.join();

    return 0;
}

/**
 OP:
 ----
 in producer thread: in producer thread: 
in producer thread: in consumer thread
consumer acquired lock: 

in producer thread: 
6
Consumer is waiting
Produce acquired lock: 5
Produce ready to write
Producer writes:  0th elem
Consumer is waiting
Produce acquired lock: 3
Produce ready to write
Producer writes:  1th elem
Consumer is waiting
Produce acquired lock: 2
Produce ready to write
Producer writes:  2th elem
Consumer is waiting
Produce acquired lock: 4
Produce ready to write
Producer writes:  3th elem
consumer is ready to read 
4
0th elem 1th elem 2th elem 3th elem 
 */
