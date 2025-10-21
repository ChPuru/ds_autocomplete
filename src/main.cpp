#include "AutocompleteSystem.h"
#include "DataLoader.h"
#include <iostream>
#include <limits>
#include <string>
#include <algorithm> 
#include <cctype>   

void printMenu() {
    std::cout << "\n--- Magic of Autocomplete System ---\n";
    std::cout << "1. Get Autocomplete Suggestions (Trie, Graph, Priority Queue)\n";
    std::cout << "2. View User Profile (Hash Table, LRU Cache)\n";
    std::cout << "3. Search for Posts by Hashtag (Inverted Index)\n";
    std::cout << "4. Find Users by Username Range (BST)\n";
    std::cout << "5. View Story Feed (Circular Linked List)\n";
    std::cout << "6. Navigate to Profile (Stack)\n";
    std::cout << "7. Go Back (Stack)\n";
    std::cout << "8. Add Task to Update Queue (Queue)\n";
    std::cout << "9. Process Update Queue\n";
    std::cout << "0. Exit\n";
    std::cout << "-------------------------------------\n";
    std::cout << "Current Page: " << std::flush;
}

int main() {
    std::string currentUsername = "jay_thacker";
    AutocompleteSystem system(currentUsername);

    // Load initial data
    DataLoader::loadData(system, "data/users.txt", "data/connections.txt", "data/posts.txt");
    
    system.createStoriesFromFriends();

    int choice;
    std::string input;

    do {
        printMenu();
        std::cout << system.getNavigationHistory().getCurrentPage() << " > ";
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            choice = -1; 
        } else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }


        switch (choice) {
            case 1: {
                std::cout << "Enter prefix: ";
                std::getline(std::cin, input);
                auto suggestions = system.getSuggestions(input);
                std::cout << "Suggestions: ";
                for (const auto& s : suggestions) {
                    std::cout << s << " ";
                }
                std::cout << std::endl;
                break;
            }
            case 2: {
                std::cout << "Enter username to view profile (Hint: use autocomplete first for exact name): ";
                std::getline(std::cin, input);
                auto profile = system.getUserProfile(input);
                if (profile) {
                    std::cout << "Username: " << profile->username << ", Display Name: " << profile->displayName << std::endl;
                } else {
                    std::cout << "User not found." << std::endl;
                }
                break;
            }
            case 3: {
                std::cout << "Enter hashtag (without #, e.g., 'tries', 'graphs'): ";
                std::getline(std::cin, input);
                std::transform(input.begin(), input.end(), input.begin(),
                               [](unsigned char c){ return std::tolower(c); });
                auto postIds = system.findPostsByHashtag(input);
                std::cout << "Posts with #" << input << ": ";
                for (const auto& id : postIds) {
                    std::cout << id << " ";
                }
                std::cout << std::endl;
                break;
            }
            case 4: {
                std::string start, end;
                std::cout << "Enter start of username range: ";
                std::getline(std::cin, start);
                std::cout << "Enter end of username range: ";
                std::getline(std::cin, end);

                if (start > end) {
                    std::swap(start, end);
                    std::cout << "(Note: Start and end of range were swapped for correct ordering)\n";
                }

                std::string inclusiveEnd = end + "~";

                auto users = system.findUsersByUsernameRange(start, inclusiveEnd);
                std::cout << "Users in range [" << start << ", " << end << "]:\n";
                for (const auto& user : users) {
                    std::cout << "- " << user.username << std::endl;
                }
                break;
            }
            case 5: {
                auto& storyFeed = system.getStoryFeed();
                if (storyFeed.isEmpty()) {
                    std::cout << "No stories in your feed." << std::endl;
                    break;
                }
                StoryNode* current = storyFeed.getHead();
                std::cout << "--- Story Feed (type 'n' for next, 'q' to quit) ---\n";
                do {
                    std::cout << "Story from " << current->author << ": \"" << current->content << "\"\n> ";
                    std::getline(std::cin, input);
                    current = current->next;
                } while (input != "q");
                break;
            }
            case 6: {
                std::cout << "Enter username to navigate to: ";
                std::getline(std::cin, input);
                system.getNavigationHistory().visit("Profile:" + input);
                std::cout << "Navigated to " << input << "'s profile." << std::endl;
                break;
            }
            case 7: {
                if (system.getNavigationHistory().canGoBack()) {
                    std::string prevPage = system.getNavigationHistory().goBack();
                    std::cout << "Went back to " << prevPage << std::endl;
                } else {
                    std::cout << "Cannot go back further." << std::endl;
                }
                break;
            }
            case 8: {
                system.updateQueue.addTask({TaskType::ADD_POST, {"new_user", "Hello world!"}});
                std::cout << "Added a new task to the update queue." << std::endl;
                break;
            }
            case 9: {
                std::cout << "Processing tasks in the queue..." << std::endl;
                system.processUpdates();
                std::cout << "Queue processed." << std::endl;
                break;
            }
            case 0:
                std::cout << "Exiting system." << std::endl;
                break;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
        }
    } while (choice != 0);

    return 0;
}