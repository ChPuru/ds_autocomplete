#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

class Graph {
public:
    void addUser(const std::string& user);
    void addConnection(const std::string& user1, const std::string& user2);
    int getSocialDistance(const std::string& fromUser, const std::string& toUser);
    std::vector<std::string> getConnections(const std::string& user);

private:
    std::unordered_map<std::string, std::unordered_set<std::string>> adjList;
};

#endif // GRAPH_H