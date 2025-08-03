#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <chrono>
#include <vector>

const int MAX_BUFFER_SIZE = 5;  // You can also make this configurable later

std::queue<int> buffer;
std::mutex mtx;
std::condition_variable cv;

int producedCount = 0;
int consumedCount = 0;
bool doneProducing = false;

int MAX_ITEMS = 20; // Now this will be set by user at runtime

void producer(int id) {
    int item = 0;
    while (true) {
        std::unique_lock<std::mutex> lock(mtx);

        if (producedCount >= MAX_ITEMS) {
            doneProducing = true;
            cv.notify_all();  // Let consumers exit
            break;
        }

        cv.wait(lock, [] { return buffer.size() < MAX_BUFFER_SIZE; });

        buffer.push(++item);
        producedCount++;
        std::cout << "[Producer " << id << "] Produced: " << item
                  << " | Total produced: " << producedCount << "\n";

        lock.unlock();
        cv.notify_all();  // Wake up consumers

        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }
}

void consumer(int id) {
    while (true) {
        std::unique_lock<std::mutex> lock(mtx);

        cv.wait(lock, [] { return !buffer.empty() || doneProducing; });

        if (buffer.empty() && doneProducing) break;

        if (!buffer.empty()) {
            int item = buffer.front();
            buffer.pop();
            consumedCount++;
            std::cout << "    [Consumer " << id << "] Consumed: " << item
                      << " | Total consumed: " << consumedCount << "\n";
        }

        lock.unlock();
        cv.notify_all();  // Wake up producers

        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}

int main() {
    int numProducers, numConsumers;

    std::cout << "Enter number of producer threads: ";
    std::cin >> numProducers;

    std::cout << "Enter number of consumer threads: ";
    std::cin >> numConsumers;

    std::cout << "Enter total number of items to be produced and consumed: ";
    std::cin >> MAX_ITEMS;

    std::vector<std::thread> producers;
    std::vector<std::thread> consumers;

    for (int i = 1; i <= numProducers; ++i) {
        producers.emplace_back(producer, i);
    }

    for (int i = 1; i <= numConsumers; ++i) {
        consumers.emplace_back(consumer, i);
    }

    for (auto& p : producers) p.join();
    for (auto& c : consumers) c.join();

    std::cout << "\n✅ All " << MAX_ITEMS << " items produced and consumed. Program exited cleanly.\n";
    return 0;
}
