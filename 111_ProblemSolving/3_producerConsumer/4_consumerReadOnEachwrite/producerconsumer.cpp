/**
 * Policy : Consumer reads as soon as any producer out of 5 writes. 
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
    cout << "In consumer thread" << endl;

    // We need to loop to consume multiple items from the different producers
    for(int i = 0; i < SIZE_BUFFER; i++) {
        unique_lock<mutex> bufLock(buff_mutex);

        // FIX: Wait while the buffer is EMPTY. Proceed if there is data.
        bufcondition.wait(bufLock, []{ 
            return !buffer.empty();
        }); 

        cout << "Consumer reads: " << buffer.front() << endl;
        buffer.pop();

        // Notify producers that space is available
        bufcondition.notify_all();
    }
}

int main() {

    vector<thread*> producers{};

    thread prot2(consumer);

    int noOfProducers = SIZE_BUFFER; 
    for(int i{0}; i<noOfProducers; i++ ) {
        producers.push_back(new thread(producer));
        this_thread::sleep_for(200ms);
    }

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
