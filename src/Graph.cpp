#include "Graph.h"
#include <queue>
#include <unordered_set>

void Graph::addUser(const std::string& user) {
    if (adjList.find(user) == adjList.end()) {
        adjList[user] = {};
    }
}

void Graph::addConnection(const std::string& user1, const std::string& user2) {
    addUser(user1);
    addUser(user2);
    adjList[user1].insert(user2);
}

std::vector<std::string> Graph::getConnections(const std::string& user) {
    if (adjList.count(user)) {
        return std::vector<std::string>(adjList[user].begin(), adjList[user].end());
    }
    return {};
}

int Graph::getSocialDistance(const std::string& fromUser, const std::string& toUser) {
    if (fromUser == toUser) return 0;
    if (adjList.find(fromUser) == adjList.end() || adjList.find(toUser) == adjList.end()) {
        return -1; 
    }

    std::queue<std::pair<std::string, int>> q;
    q.push({fromUser, 0});
    std::unordered_set<std::string> visited;
    visited.insert(fromUser);

    while (!q.empty()) {
        auto [currentUser, distance] = q.front();
        q.pop();

        if (currentUser == toUser) {
            return distance;
        }

        for (const auto& neighbor : adjList[currentUser]) {
            if (visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                q.push({neighbor, distance + 1});
            }
        }
    }
    return -1; 
}