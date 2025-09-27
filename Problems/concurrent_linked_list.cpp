#include <iostream>
#include <mutex>
#include <thread>
#include <cassert>
#include <chrono>

const int MAX = 1000;

class LinkedList{
    struct Node
    {
        int data{};
        Node* next{ nullptr };
    };

    Node* m_head{};
    std::mutex m_listLock{};

public:
    void insert_at_k(int val, int k){
        if(k < 0){
            throw std::out_of_range{"k < 0"};
        }

        // Moving this code here for more concurrency
        // Allocate the node
        Node* to_insert{};
        try{
            to_insert = new Node{val, nullptr};
        }
        catch(const std::exception &e){
            std::cerr << "Couldn't allocate memory " << std::endl;
            throw;
        }

        // Find the curr node after which we need to insert
        std::lock_guard<std::mutex> lock(m_listLock);
        Node* curr_node = m_head;
        int curr = 0;
        while(curr_node && curr < k){
            curr_node = curr_node -> next;
            ++curr;
        }
        if(curr < k){
            delete to_insert;
            throw new std::out_of_range("too large k");
        }
        
        // update pointers
        if(curr_node){
            to_insert -> next = curr_node -> next;
            curr_node -> next = to_insert;
        }
        else{
            m_head = to_insert;
        }
    }

    void printList() const {
        int count = 0;
        Node* curr_node = m_head;
        while(curr_node){
            ++count;
            std::cout << curr_node -> data << ',';
            curr_node = curr_node -> next;
        }
        std::cout << std::endl;
        assert(count == 2*MAX);
    }

    ~LinkedList(){
        std::lock_guard<std::mutex> lock(m_listLock);
        Node* curr = m_head;
        while (curr)
        {
            Node* to_delete = curr;
            curr = curr -> next;
            delete to_delete;
        }
    }
};

void fun1(LinkedList& list){
    for(int i=1; i<=MAX; ++i){
        list.insert_at_k(i,0);
    }
}

void fun2(LinkedList& list){
    for(int i=MAX+1; i<=2*MAX; ++i){
        list.insert_at_k(i,0);
    }
}

int main(){
    LinkedList list{};  
    
    try{
        auto time1 = std::chrono::high_resolution_clock::now();
        std::thread t1(fun1, std::ref(list));
        std::thread t2(fun2, std::ref(list));
        auto time2 = std::chrono::high_resolution_clock::now();

        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(time2 - time1).count();
        std::cout << "Duration: " << ms << "ms" << '\n';
        t1.join();
        t2.join();
    }
    catch(const std::exception& e){
        std::cout << e.what() << std::endl;
    }
    catch(...){
        std::cerr << "something wrong happened" << std::endl;
    }

    list.printList();
    return 0;
}