#include "task2.h"

#include <chrono>
#include <iostream>
#include <thread>
#include <vector>

static bool tryProcessFromQueue(
    int workerId,
    SharedQueue& q,
    int queueNumber
) {
    if (!q.slots.try_acquire()) {
        return false;
    }

    std::string task;
    {
        std::unique_lock<std::mutex> lock(q.mtx);
        if (q.tasks.empty()) {
            q.slots.release();
            return false;
        }
        task = q.tasks.front();
        q.tasks.pop();
    }

    std::cout << "[Worker " << workerId << "] Processing from Q"
              << queueNumber << ": " << task << "\n";

    std::this_thread::sleep_for(std::chrono::milliseconds(300));

    std::cout << "[Worker " << workerId << "] Done with: " << task << "\n";

    {
        std::unique_lock<std::mutex> lock(q.mtx);
        q.tasks.push(task);
    }

    q.slots.release();
    return true;
}

void workerTask(
    int workerId,
    SharedQueue& queue1,
    SharedQueue& queue2,
    std::atomic<bool>& running
) {
    while (running.load()) {
        if (tryProcessFromQueue(workerId, queue1, 1)) {
            continue;
        }
        if (tryProcessFromQueue(workerId, queue2, 2)) {
            continue;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

void runWorkers() {
    constexpr int NUM_WORKERS = 5;
    constexpr int Q1_CAPACITY  = 3;
    constexpr int Q2_CAPACITY  = 2;

    SharedQueue queue1(Q1_CAPACITY);
    SharedQueue queue2(Q2_CAPACITY);

    for (int i = 1; i <= 6; ++i) {
        queue1.tasks.push("Q1_Task_" + std::to_string(i));
    }
    for (int i = 1; i <= 4; ++i) {
        queue2.tasks.push("Q2_Task_" + std::to_string(i));
    }

    std::atomic<bool> running(true);

    std::vector<std::thread> workers;
    workers.reserve(NUM_WORKERS);
    for (int i = 1; i <= NUM_WORKERS; ++i) {
        workers.emplace_back(workerTask, i,
            std::ref(queue1),
            std::ref(queue2),
            std::ref(running));
    }

    std::this_thread::sleep_for(std::chrono::seconds(4));
    running.store(false);

    for (auto& w : workers) {
        w.join();
    }

    std::cout << "[Workers] All workers finished.\n";
}
