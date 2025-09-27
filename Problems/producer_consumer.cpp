// #include <iostream>
// #include <mutex>
// #include <thread>
// #include <condition_variable>
// #include <cassert>
// #include <vector>

// const int BUF_SIZE = 5;
// const int N = 3;

// int currItems = 0;
// std::mutex m;
// std::condition_variable empty, full;

// class Producer{
//     int m_id{};
// public:
//     Producer() = default;

//     Producer(int id): m_id{ id } {}

//     void produce(){
//         while (1)
//         {
//             std::unique_lock<std::mutex> lock(m);
//             empty.wait(lock, []{ return currItems < BUF_SIZE; });   
//             ++currItems;
//             assert(currItems <= BUF_SIZE);
//             std::cout << "Producer " << m_id << " curr items: " << currItems << std::endl;
//             full.notify_one();
//         }
//     }
// };  

// class Consumer{
//     int m_id{};
// public:
//     Consumer(int id): m_id{ id } {}

//     void consume(){
//         while (1)
//         {
//             std::unique_lock<std::mutex> lock(m);
//             full.wait(lock, []{ return currItems!=0; });   
//             --currItems;
//             assert(currItems >= 0);
//             std::cout << "Consumer " << m_id << " curr items: " << currItems << std::endl;
//             empty.notify_one();
//         }
//     }
// };


// int main(){
//     std::vector<Producer> producers;
//     std::vector<Consumer> consumers;
//     std::vector<std::thread> producerThreads;
//     std::vector<std::thread> consumerThreads;
//     for(int i=0; i<N; ++i){
//         producers.emplace_back(i);
//     }
//     for(int i=0; i<N; ++i){
//         consumers.emplace_back(i);
//     }
//     for(auto& producer: producers){
//         producerThreads.emplace_back(&Producer::produce, &producer);
//     }
//     for(auto& consumer: consumers){
//         consumerThreads.emplace_back(&Consumer::consume, &consumer);
//     }
//     for(auto& t: producerThreads) t.join();
//     for(auto& t: consumerThreads) t.join();
//     return 0;
// }


#include <iostream>
#include <condition_variable>
#include <mutex>
#include <thread>
#include <queue>
#include <vector>

/**
 * Requirements -
 * 1. A producer does not add data to a full buffer.
   2. A consumer does not remove data from an empty buffer.
   3. Multiple producers and consumers do not access the buffer simultaneously, preventing race conditions.
 */

class Resource{
    std::deque<int> m_q{};
    static constexpr int MAX_SIZE = 10;
public:
    Resource(): m_q{} {}

    // add the items at the end of the queue
    void add_item(int val){
        m_q.push_back(val);
    }

    // Remove the item from the front of the queue
    int remove_item(){
        int val = m_q.front();
        m_q.pop_front();
        return val;
    }

    bool isEmpty() const {
        return m_q.size() == 0;
    }

    bool isFull() const {
        return m_q.size() == MAX_SIZE;
    }

    static int getMaxSize() {
        return MAX_SIZE;
    }
};

Resource resource{};
std::mutex m{};
std::condition_variable canConsume{}, canProduce{};

class Producer{
    int m_id{};
public:
    Producer() = default;
    Producer(int id): m_id{ id } {}

    void produce(){
        while(true){
            std::unique_lock<std::mutex> lock(m);
            canProduce.wait(lock, []() { return !resource.isFull(); });
            resource.add_item(m_id * m_id);
            std::cout << "Producer " << m_id << " put " << m_id * m_id << std::endl;
            canConsume.notify_one();
        }
    }
};


class Consumer{
    int m_id{};
public:
    Consumer() = default;
    Consumer(int id): m_id{ id } {}

    void consume(){
        while(true){
            std::unique_lock<std::mutex> lock(m);
            canConsume.wait(lock, []() { return !resource.isEmpty(); });
            int item = resource.remove_item();
            std::cout << "Consumer " << m_id << " consumd " << item << std::endl;
            canProduce.notify_one();
        }
    }
};

const int PRODUCER_COUNT = 5;
const int CONSUMER_COUNT = 5;


int main(){
    std::vector<Producer> producers(PRODUCER_COUNT);
    std::vector<Consumer> consumers(CONSUMER_COUNT);
    for(int i=0; i<PRODUCER_COUNT; ++i){
        producers[i] = Producer{i};
    }
    for(int i=0; i<CONSUMER_COUNT; ++i){
        consumers[i] = Consumer{i};
    }

    std::vector<std::thread> producerThreads(PRODUCER_COUNT);
    std::vector<std::thread> consumerThreads(CONSUMER_COUNT);
    for(int i=0; i<PRODUCER_COUNT; ++i){
        producerThreads[i] = std::move(std::thread(&Producer::produce, &producers[i]));
    }
    for(int i=0; i<CONSUMER_COUNT; ++i){
        consumerThreads[i] = std::move(std::thread(&Consumer::consume, &consumers[i]));
    }

    for(int i=0; i<PRODUCER_COUNT; ++i){
        producerThreads[i].join();
    }
    for(int i=0; i<CONSUMER_COUNT; ++i){
        consumerThreads[i].join();
    }
    return 0;
}