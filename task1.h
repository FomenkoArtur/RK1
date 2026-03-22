#pragma once

#include <atomic>
#include <condition_variable>
#include <mutex>

void runPipeline();

void stageWorker(
    int stageId,
    std::atomic<int>& currentStage,
    std::mutex& mtx,
    std::condition_variable& cv
);
