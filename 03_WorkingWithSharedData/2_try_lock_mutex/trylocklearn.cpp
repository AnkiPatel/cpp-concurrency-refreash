#include <iostream> 
#include <thread> 
#include <mutex>


using namespace std; 

mutex the_mutex;

void task1()
{
	std::cout << "Task1 trying to lock the mutex" << std::endl;
	the_mutex.lock();
	std::cout << "Task1 : locked the mutex" << std::endl;
	std::this_thread::sleep_for(500ms);
	std::cout << "Task1 : unlocking the mutex" << std::endl;
	the_mutex.unlock();
}

void task2()
{
	std::this_thread::sleep_for(100ms);
	std::cout << "Task2 trying to lock the mutex" << std::endl;
	while (!the_mutex.try_lock()) {
		std::cout << "Task2 could not lock the mutex" << std::endl;
		std::this_thread::sleep_for(100ms);
	}
	std::cout << "Task2 has locked the mutex" << std::endl;
	the_mutex.unlock();
}


int main() {
    cout << "test starts: " << endl;

    thread thr1(task1);
	thread thr2(task2);
	
	thr1.join();
	thr2.join();

    return 0; 
}