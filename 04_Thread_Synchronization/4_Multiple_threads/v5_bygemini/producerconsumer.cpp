#include <iostream>
#include <mutex>
#include <condition_variable> 
#include <queue>
#include <thread>
#include <vector>

using namespace std;

mutex buff_mutex; 
condition_variable bufcondition; 
queue<string> buffer;
const int SIZE_BUFFER = 4;

void producer() {
    cout << "In producer thread: " << this_thread::get_id() << endl;
    static int counter{0};

    unique_lock<mutex> bufLock(buff_mutex);
   
    // FIX: Wait while the buffer is FULL. Proceed if there is space.
    bufcondition.wait(bufLock, []{
        return buffer.size() < SIZE_BUFFER; 
    });

    this_thread::sleep_for(200ms); // Simulate work
    string elem = to_string(++counter) + "th elem";
    cout << "Producer writes: " << elem << endl;
    buffer.push(elem);

    // Notify consumers that data is available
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
    vector<thread> producers; // Avoid raw pointers and 'new'
    int noOfProducers = SIZE_BUFFER; 

    // Start consumer first or second, it doesn't matter now
    thread cons2(consumer);

    for(int i = 0; i < noOfProducers; i++) {
        producers.push_back(thread(producer));
        this_thread::sleep_for(50ms);
    }

    for(auto& t : producers) {
        t.join();
    }
    cons2.join();

    return 0;
}
