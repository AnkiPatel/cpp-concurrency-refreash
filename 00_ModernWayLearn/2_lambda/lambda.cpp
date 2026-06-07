#include <iostream> 
#include <vector>
#include <algorithm>


using namespace std; 


void learn_simpleLambda() {
     //c++14 way 
    auto returValOne = [](int arg) {
        return 2*arg;
    };

    //Call the lambda with argument 
    auto returValTwo = [] (int arg) {
        return 2*arg;
    }(5);

   cout << "calling lam with argument 5: " << returValTwo << endl; 

}

struct my_functor {
    void operator()(int a) {
        cout << (a+a) << endl;
    }
};

void using_functor() {

    my_functor mfunction; //functor creation
    vector<int> vec {3,4,5};
    for_each(vec.begin(), vec.end(), mfunction); // NOTE: Use of functor

    //Using lambda expression 
    vector<int> vec3 {3,9,1};
    for_each(vec3.begin(), vec3.end(), [](int a ) {
        cout << (a+a) << endl;
    });

    cout << endl;
}


void learn_captrue() {
    int n {2};

	// Captures the local variable n by reference
	auto result = [&n] (int arg) { return (++n * arg); }(3);
	
	cout << "n = " << n << " Result: " << result << endl;
}

void all_learn() {

    int divisor = 3;

    vector<int> vec {3,14,9,2,15,19,21};
    //Printing those values which are divisible by 3
    for_each(vec.begin(), vec.end(), 
        [&divisor] (int n) {
            if(n % divisor == 0) {
                cout << n << endl;
            }
        }

    );
}



int main() {
   learn_simpleLambda(); 

   using_functor();

   learn_captrue();

   all_learn();

   return 0;
}