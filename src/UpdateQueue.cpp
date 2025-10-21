#include "UpdateQueue.h"

void UpdateQueue::addTask(const UpdateTask& task) {
    taskQueue.push(task);
}

UpdateTask UpdateQueue::getNextTask() {
    UpdateTask task = taskQueue.front();
    taskQueue.pop();
    return task;
}

bool UpdateQueue::hasTasks() const {
    return !taskQueue.empty();
}