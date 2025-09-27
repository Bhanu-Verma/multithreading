#include <iostream>
#include <thread>

class A{
public:
    void run(int x){
        while(x){
            std::cout << "x=" << x << std::endl;
            --x;
        }
    }
};

int main(){
    A a;
    std::thread t(&A::run, &a, 10);
    t.join();
    return 0;
}