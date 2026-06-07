#include <chrono> 

using namespace std;

int main() {
    chrono::seconds(2); // 2 seconds inteval
    chrono::microseconds(20); // 20 microsecond interval 

    /// Literal suffixes added in C++14
	using namespace std::literals;
	2s;
	20ms;
	50us;
}