#include <iostream>
#include <optional>
#include <mutex>

template<typename T>
class Queue{
    struct Node
    {
        T data{};
        Node* next{};
    };

    Node* getNode(const T& val){
        Node* newNode;
        try{
            newNode = new Node{val, nullptr};
        }
        catch(const std::bad_alloc& e){
            std::cerr << "Cannot allocate more memory " << std::endl;
            std::exit(-1);
        }
        return newNode;
    }

public:
    Queue(){
        Node* temp = getNode(T());
        m_head = m_tail = temp;
    }   

    void enque(const T& val){
        Node* temp = getNode(val);
        std::unique_lock<std::mutex> lock(m_tailMutex);
        m_tail -> next = temp;
        m_tail = temp;
    }

    std::optional<T> deque(){
        std::unique_lock<std::mutex> lock(m_headMutex);
        Node* temp = m_head;
        Node* newHead = m_head -> next;
        if(newHead == nullptr){
            std::cerr << "queue is empty " << std::endl;
            return {};
        }
        m_head = newHead;
        delete temp;
        return newHead->data;
    }   

    ~Queue(){
        Node* curr = m_head;
        while (curr)
        {
            Node* next = curr -> next;
            delete curr;
            curr = next;
        }
    }

private:
    Node* m_head{};
    Node* m_tail{};
    std::mutex m_headMutex{};
    std::mutex m_tailMutex{};
};



int main(){
    Queue<int> q;
    for(int i=0; i<10; i++){
        q.enque(i);
    }
    for(int i=0; i<10; ++i){
        std::optional<int> val = q.deque();
        if(val){
            std::cout << *val << ' ';
        }
        else{
            std::cout << "Popped from empty queue\n";
        }
    }
    for(int i=0; i<10; i++){
        q.enque(i);
    }
    for(int i=0; i<10; ++i){
        std::optional<int> val = q.deque();
        if(val){
            std::cout << *val << ' ';
        }
        else{
            std::cout << "Popped from empty queue\n";
        }
    }
    std::cout << '\n';
}