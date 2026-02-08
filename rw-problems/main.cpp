#include <thread>
#include <iostream>
#include <chrono>
#include <stdlib.h>

const int MAX = 10000;
const int THREADS_NUM = 10;

// head <--- tail
// head: データ取り出し位置
// tail: データ挿入位置

class LingBuffer
{
public:
    LingBuffer(int capacity) : capacity(capacity), head(0), tail(0) {
                               };
    ~LingBuffer() {};

    void push(int data)
    {
        if ((tail + 1) % capacity == head)
        {
            std::cerr << "Buffer is max" << std::endl;
            return;
        }
        buffer[tail] = data;
        tail = (tail + 1) % capacity;
    }
    int pull()
    {
        if (head == tail)
        {
            std::cerr << "No data on Buffer" << std::endl;
            return NULL;
        }
        int res = buffer[head];
        head = (head + 1) % capacity;
        return res;
    };
    void printBuffer()
    {
        std::cout << "[";
        for (int i = head; i != tail; i++)
        {
            std::cout << buffer[i] << " ";
        }
        std::cout << "]\n";
    }

private:
    int buffer[MAX] = {0};
    int capacity;
    int head;
    int tail;
};

class Producer
{
public:
    Producer() : num(0)
    {
        id = count++;
    }
    ~Producer() {}

    void push(LingBuffer &lb)
    {
        lb.push(id * 10 + num);
        num++;
    }

    void push_n_times(LingBuffer &lb, int n)
    {
        for (auto i = 0; i < n; i++)
        {
            push(lb);
        }
    }

private:
    int id;
    int num;
    inline static int count = 0;
};

int main()
{
    int seed = 0;
    srand(seed);

    LingBuffer lb(MAX);
    Producer producers[THREADS_NUM];
    for (auto &p : producers)
    {
        p = Producer();
    }

    std::thread push_threads[THREADS_NUM];

    for (int i = 0; i < THREADS_NUM; ++i)
    {
        push_threads[i] = std::thread(&Producer::push_n_times, &producers[i], std::ref(lb), 100);
    }

    for (int i = 0; i < THREADS_NUM; ++i)
    {
        push_threads[i].join();
    }
    lb.printBuffer();
}
