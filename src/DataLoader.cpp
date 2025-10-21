#include "DataLoader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <chrono>

void DataLoader::loadData(AutocompleteSystem& system, const std::string& userFile, const std::string& connectionFile, const std::string& postFile) {
    std::ifstream userIn(userFile);
    std::string line;
    if (!userIn) {
        std::cerr << "Error: Cannot open user file " << userFile << std::endl;
        return;
    }
    while (std::getline(userIn, line)) {
        if (!line.empty()) {
            system.addUser(line, line); 
        }
    }
    userIn.close();
    std::cout << "Loaded users." << std::endl;

    std::ifstream connIn(connectionFile);
    if (!connIn) {
        std::cerr << "Error: Cannot open connection file " << connectionFile << std::endl;
        return;
    }
    while (std::getline(connIn, line)) {
        std::stringstream ss(line);
        std::string user1, user2;
        ss >> user1 >> user2;
        if (!user1.empty() && !user2.empty()) {
            system.addConnection(user1, user2);
        }
    }
    connIn.close();
    std::cout << "Loaded connections." << std::endl;

    std::ifstream postIn(postFile);
    if (!postIn) {
        std::cerr << "Error: Cannot open post file " << postFile << std::endl;
        return;
    }
    while (std::getline(postIn, line)) {
        std::stringstream ss(line);
        std::string author;
        ss >> author;
        std::string content;
        std::getline(ss, content);
        if (!author.empty() && !content.empty()) {
            // Remove leading space from content
            if (content.front() == ' ') {
                content.erase(0, 1);
            }
            system.createPost(author, content);
        }
    }
    postIn.close();
    std::cout << "Loaded posts." << std::endl;
}