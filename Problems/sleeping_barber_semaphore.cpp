#include <bits/stdc++.h>
using namespace std;

queue<int> g_customers{};
mutex io_mut{};
std::mt19937_64 rng(std::random_device{}());
const int MAX_SEATS = 5;

binary_semaphore m{ 1 };      // Acts as the lock for queue
binary_semaphore fuck{ 0 };
atomic<bool> shop_open{ true };

void cut(int id){
    std::unique_lock lock(io_mut);
    std::cout << "Barber cutting hair of customer " << id << std::endl;
    // simulate haircut
    this_thread::sleep_for(chrono::milliseconds(200 + (id % 5) * 50));
}

void Barber(){
    while (true)
    {
        m.acquire();
        while(g_customers.empty()){
            m.release();
            if(!shop_open) break;
            fuck.acquire();
            m.acquire();
        }
        if(!shop_open) break;
        int currCustomer = g_customers.front();
        g_customers.pop();
        m.release();
        cut(currCustomer);
    }
    {
        std::unique_lock<mutex> lock(io_mut);
        cout << "Closing the shop now" << std::endl;
    }
}

void showArrival(int id){
    std::unique_lock lock(io_mut);
    std::cout << "Customer " << id << " arrived at the shop" << std::endl;
}

void showDeparture(int id){
    std::unique_lock lock(io_mut);
    std::cout << "Customer " << id << " left the shop due to no seat" << std::endl;
}

void arrive(int id){
    showArrival(id);
    m.acquire();
    if(g_customers.size() >= (MAX_SEATS-1)){
        m.release();
        showDeparture(id);
        return;
    }
    g_customers.push(id);
    if(g_customers.size() == 1){
        fuck.release();
    }
    m.release();
}

void customer(int id) {
    for(int i=0; i<1; i++){
        arrive(id);
        uniform_int_distribution<int> d(200, 800);
        this_thread::sleep_for(chrono::milliseconds(d(rng)));
    }
}

int main(){
    std::thread barber_thread(Barber);
    vector<thread> customers;
    for(int i=0; i<10; ++i){
        customers.emplace_back(customer, i);
    }
    for(int i=0; i<10; ++i){
        customers[i].join();
    }
    shop_open = false;
    fuck.release();
    barber_thread.join();
    return 0;
}