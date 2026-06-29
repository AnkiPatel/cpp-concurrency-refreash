#include <iostream>
#include <thread>
#include <condition_variable> 
#include <mutex>


using namespace std; 


string dataBuffer; 

mutex rwmutex; 

condition_variable conditionForData;

// bool flag for predicate
bool isDataWritten {false}; 

void readerTask() {

    cout << "In reader work: " << endl; 
    unique_lock<mutex> uqi_lc_reader(rwmutex); 
    cout << "reader critical section, acquired lock" << endl; 

    cout << "Reader going to sleep till writer notify" << endl;

    //wait till condition is valide for read
    // Lambda predicate that checks the flag : if reader thread wake up even if writer didnt notify (Spurious Wakeup), it will first check variable value. if variable value is false, it will again go for wait. 
    conditionForData.wait(uqi_lc_reader, [] {return isDataWritten ; }); 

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
    this_thread::sleep_for(2s); 
    cout << "Writing on buffer after sleeping 200ms" << endl;
    dataBuffer += " Next"; 

    //set the flag 
    isDataWritten = true;

    //work over 
    //Good rule: unlock and then notify 
    rwmutex.unlock();
    cout << "writer done" << endl;
    conditionForData.notify_one();
    cout << "writer after notify" << endl;

}

int main() {

    dataBuffer = "startTag: ";

    cout << "Initial value: " << endl;

    thread readerThread(readerTask);
    this_thread::sleep_for(200ms);
    thread writerThread(writerTask_v1); 

    //NOTE: We are starting write thread purposefully first. if we start read thread first, we will hit thread "lost wakeup". Speciall with writerTask_v0
   
    writerThread.join();
    readerThread.join();



    return 0;
}