#include <iostream>

#include "task1.h"
#include "task2.h"

int main() {
    std::cout << "=== Task 1: Pipeline with Mutexes & Condition Variables ===\n";
    runPipeline();

    std::cout << "\n=== Task 2: Queue Synchronization with Semaphores ===\n";
    runWorkers();

    return 0;
}
