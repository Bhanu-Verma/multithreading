#include <iostream>
#include <thread>
#include <mutex>
#include <sstream>
#include <chrono>

/**
 * Syntax-> std::try_lock(m1, m2,..., mn);
 * 
 * Notes: 1. Tries to lock all the lockable objects passed in it one by one in given order
 *        2. Success -> return -1
 *           Failure -> index of lockable that couldn't be locked
 *        3. On failure release all the mutexes locked before
 *        4. In case of exception as well all the locks are released before throwing
 *        5. Non-blocking (don't wait if some lock you couldn't lock)
 */

int x=0, y=0;
int consumed = 0;
std::mutex m_x{}, m_y{};

void produce_x(){
    for(int i=0; i<10; ++i){
        m_x.lock();
        ++x;
        std::stringstream s{};
        s << "x: " << x << std::endl;
        std::cout << s.str();
        m_x.unlock();
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

void produce_y(){
    for(int i=0; i<10; ++i){
        m_y.lock();
        ++y;
        std::stringstream s{};
        s << "y: " << y << std::endl;
        std::cout << s.str();
        m_y.unlock();
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

void consume(){
    int count =0;
    while (1)
    {
        int res = std::try_lock(m_x, m_y);
        if(res == -1){
            if(x!=0 && y!=0){
                consumed += x;
                consumed += y;
                x = 0;
                y = 0;
                ++count;
                std::stringstream s{};
                s << "After " << count << "th consumption, consumed = " << consumed << std::endl;
                std::cout << s.str();
            }
            m_x.unlock();
            m_y.unlock();
            if(count == 10){
                break;
            }
        }
    }
}

int main(){
    std::thread t1(produce_x);
    std::thread t2(produce_y);
    std::thread t(consume);

    t1.join();
    t2.join();
    t.join();
    return 0;
}

