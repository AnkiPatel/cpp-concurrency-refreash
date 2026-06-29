/* Condition variable example

The reader thread waits for a notification
The writer thread modifies the shared variable "sdata"
The writer thread sends a notification
The reader thread receives the notification and resumes
The reader thread uses the new value of the shared data */


//lost wakeup: writer write down the data and notify, before even reader start to wait. you have to kill the process as reader will be keep waiting
/**
 Initial value: 
In writer work: 
writer critical section, acquired lock
In reader work: 
Writing on buffer after sleeping 200ms
writer done, going to notify
writer after notify
reader critical section, acquired lock
Reader going to sleep till writer notify
^C
 */

#include <iostream>
#include <thread>
#include <condition_variable> 
#include <mutex>


using namespace std; 


string dataBuffer; 

mutex rwmutex; 

condition_variable conditionForData;


void readerTask() {

    cout << "In reader work: " << endl; 
    unique_lock<mutex> uqi_lc_reader(rwmutex); 
    cout << "reader critical section, acquired lock" << endl; 

    cout << "Reader going to sleep till writer notify" << endl;
    //wait till condition is valide for read
    conditionForData.wait(uqi_lc_reader); //we wait and till that mutex is unlocked. now this thread will be sleeping till conditional variable trigger the wackup

    // The condition variable has woken this thread up
	// and locked the mutex

    cout << "Reader woke "<< endl;
    cout << "Reader consuming data: " << dataBuffer << endl;
}

//Below is better version. Just Ankita's personal choice
void writerTask_v1() {
    cout << "In writer work: " << endl;

    unique_lock<mutex> uqni_lc_writer(rwmutex); 
    cout << "writer critical section, acquired lock" << endl; 
    
    // simulating working 
    this_thread::sleep_for(200ms); 
    cout << "Writing on buffer after sleeping 200ms" << endl;
    dataBuffer += " Next"; 

    //work over 
    //Good rule: unlock and then notify 
    rwmutex.unlock();
    cout << "writer done" << endl;
    conditionForData.notify_one();
    cout << "writer after notify" << endl;

}

// version by tutor
// Note: with this, program is going in "lost wakeup" again and again. successful run is based on sleep_for value. 
void writerTask_v0() {
    cout << "In writer work: " << endl;

    //Below parenthesis creat a scope for the lock_guard. 
    //When lock_guard out of scope, internally it will do mutex unlock. 
    {
        lock_guard<mutex> lg_m(rwmutex); 
        cout << "writer critical section, acquired lock" << endl; 

        // simulating working 
        this_thread::sleep_for(2s); 
        cout << "Writing on buffer after sleeping 200ms" << endl;
        dataBuffer += " Next_V0";
    }

    cout << "writer done, going to notify" << endl;
    conditionForData.notify_one();
    cout << "writer after notify" << endl;

}


int main() {

    dataBuffer = "startTag: ";

    cout << "Initial value: " << endl;

    thread readerThread(readerTask);
    thread writerThread(writerTask_v0); 

    //NOTE: We are starting write thread purposefully first. if we start thread thread first, we will hit thread "lost wakeup". Speciall with writerTask_v0
   
    writerThread.join();
    readerThread.join();



    return 0;
}
// with writerTask_v1 
/**
 * OP:
 * ----
Initial value: 
In reader work: 
reader critical section, acquired lock
Reader going to sleep till writer notify
In writer work: 
writer critical section, acquired lock
Writing on buffer after sleeping 200ms
writer done
writer after notify
Reader woke 
Reader consuming data: startTag:  Next
 */

 // with writerTask_v0
 /**
  * OP:
  * ----
Initial value: 
In reader work: 
In writer work: 
reader critical section, acquired lock
Reader going to sleep till writer notify
writer critical section, acquired lock
Writing on buffer after sleeping 200ms
writer done, going to notify
writer after notify
Reader woke 
Reader consuming data: startTag:  Next_V0
  */
