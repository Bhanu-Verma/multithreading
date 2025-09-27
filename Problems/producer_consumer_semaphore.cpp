#include <iostream>
#include <semaphore>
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
std::binary_semaphore m{1};      // Used for mutual exclusion
std::counting_semaphore canProduce{Resource::getMaxSize()}, canConsume{0};

class Producer{
    int m_id{};
public:
    Producer() = default;
    Producer(int id): m_id{ id } {}

    void produce(){
        while(true){
            canProduce.acquire();
            m.acquire();
            resource.add_item(m_id * m_id);
            std::cout << "Producer " << m_id << " put " << m_id * m_id << std::endl;
            m.release();
            canConsume.release();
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
            canConsume.acquire();
            m.acquire();
            int item = resource.remove_item();
            std::cout << "Consumer " << m_id << " consumd " << item << std::endl;
            m.release();
            canProduce.release();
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