#include <iostream>
#include <thread>
#include <chrono>

// JOIN:
// join mtlb wait kro thread k khtm hone ka
// NOTE: double join terminates the prgram
// Joinable() ==> Tells if the thread is joinable or not


// DETACH: 
// detaching twice also terminates the program
// use Joinable() to be sure that detach can be called on the thread

// VVI: After creating any thread either join it or detach it. Don't keep it as it is.

void run(int count){
    while (count--)
    {
        std::cout << "Threading" << std::endl;
    }
    std::this_thread::sleep_for(std::chrono::seconds(5));
}

int main(){
    std::thread t(run, 10);
    // t.join();
    // if(t.joinable()) t.join();

    std::cout << "main()" << std::endl;
    t.detach();
    std::cout << "main() after " << std::endl;
    return 0;
}