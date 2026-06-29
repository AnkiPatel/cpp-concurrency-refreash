#include <iostream>
#include <mutex>
#include <vector>
#include <thread>

using namespace std;

//Starting in C++11, the language specification guarantees that static local variable initialization is completely thread-safe. 

class LogPrinter {


    private:
        LogPrinter() {};
        LogPrinter(const LogPrinter&) = delete;
        LogPrinter(LogPrinter&&) = delete;
        const LogPrinter & operator=(const LogPrinter&) = delete;
        const LogPrinter & operator=(LogPrinter&&) = delete;

    public: 
        static LogPrinter&  getInstance() {
            static LogPrinter lprinter;
            return lprinter;
        }

        void printData(const string& msg){
            cout << "LOGGER: " << msg << endl;
        }

};

void printMsgTask(int id) {
    LogPrinter& printer = LogPrinter::getInstance();
    cout << &printer << endl;
    string msg = to_string(id) + " data";
    printer.printData(msg);
}

int main() {

    vector< thread *> threadPool{}; 
    const int poolsize = 5;

    for(int i{0}; i < poolsize; i++) {
        threadPool.push_back(new thread(printMsgTask, i));
        this_thread::sleep_for(200ms);
    }

    for(auto t : threadPool) {
        t->join();
    }

    return 0;
}

/**
 OP:
 ----
 0x7ff66f5f70d0
LOGGER: 0 data
0x7ff66f5f70d0
LOGGER: 1 data
0x7ff66f5f70d0
LOGGER: 2 data
0x7ff66f5f70d0
LOGGER: 3 data
0x7ff66f5f70d0
LOGGER: 4 data
 */