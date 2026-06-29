/**
 * Policy : 5 producer write one time in the buffer, when consumer get chance, it will read all the elements at once. 
 * 
 */

/**
 * understand this 
 * 
 * cv.wait(u_lc, [] { buffer.size() < SIZE_BUFFER}); 
 * Meaing... thread will go in wait until given condtion keep coming true. the moment condition become false, thread will acquire the lock. 
 * 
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

const int SIZE_BUFFER = 4;


void producer() {

    cout << "in producer thread: " << endl;
    static int counter{0};

    unique_lock bufLock(buff_mutex);
    cout << "Produce acquired lock: " << this_thread::get_id() <<  endl;
   
    //  // FIX: Wait while the buffer is FULL. Proceed if there is space.
    // producer waiting for consumer to read

    bufcondition.wait(bufLock, []{
        return (buffer.size() < SIZE_BUFFER); 
    });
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

    //wait till single elem can be written
    bufcondition.wait(bufLock, []{ return (buffer.size() == SIZE_BUFFER) ;}); // wait while buffer is not full, once buffer is full, it will acquire the lock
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
        this_thread::sleep_for(200ms);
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
in producer thread: 
Produce acquired lock: 2
Produce ready to write
Producer writes:  0th elem
in producer thread: 
Produce acquired lock: 3
Produce ready to write
Producer writes:  1th elem
in producer thread: 
Produce acquired lock: 4
Produce ready to write
Producer writes:  2th elem
in producer thread: 
Produce acquired lock: 5
Produce ready to write
Producer writes:  3th elem
In consumer thread
Consumer reads: 0th elem
Consumer reads: 1th elem
Consumer reads: 2th elem
Consumer reads: 3th elem
 
 */
