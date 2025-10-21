#ifndef UPDATEQUEUE_H
#define UPDATEQUEUE_H
#include <queue>
#include <string>
#include <utility>
enum class TaskType { ADD_USER, ADD_CONNECTION, ADD_POST };
struct UpdateTask {
TaskType type;
std::pair<std::string, std::string> data;
};
class UpdateQueue {
public:
void addTask(const UpdateTask& task);
UpdateTask getNextTask();
bool hasTasks() const;
private:
std::queue<UpdateTask> taskQueue;
};
#endif // UPDATEQUEUE_H