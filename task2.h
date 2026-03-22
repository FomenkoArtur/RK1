#pragma once

#include <atomic>
#include <mutex>
#include <queue>
#include <semaphore>
#include <string>

struct SharedQueue {
    std::queue<std::string> tasks;
    std::mutex mtx;
    std::counting_semaphore<10> slots;

    explicit SharedQueue(int capacity) : slots(capacity) {}

    SharedQueue(const SharedQueue&) = delete;
    SharedQueue& operator=(const SharedQueue&) = delete;
};

void workerTask(
    int workerId,
    SharedQueue& queue1,
    SharedQueue& queue2,
    std::atomic<bool>& running
);

void runWorkers();
