#include "task1.h"

#include <chrono>
#include <iostream>
#include <thread>
#include <vector>

void stageWorker(
    int stageId,
    std::atomic<int>& currentStage,
    std::mutex& mtx,
    std::condition_variable& cv
) {
    std::unique_lock<std::mutex> lock(mtx);
    cv.wait(lock, [&]() {
        return currentStage.load() == stageId;
    });

    std::cout << "[Pipeline] Stage " << stageId + 1 << " started.\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(400));
    std::cout << "[Pipeline] Stage " << stageId + 1 << " completed.\n";

    currentStage.fetch_add(1);
    cv.notify_all();
}

void runPipeline() {
    constexpr int TOTAL_STAGES = 4;

    std::atomic<int> currentStage(0);
    std::mutex mtx;
    std::condition_variable cv;

    std::vector<std::thread> threads;
    threads.reserve(TOTAL_STAGES);

    for (int i = 0; i < TOTAL_STAGES; ++i) {
        threads.emplace_back(stageWorker, i,
            std::ref(currentStage),
            std::ref(mtx),
            std::ref(cv));
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "[Pipeline] All stages completed.\n";
}
