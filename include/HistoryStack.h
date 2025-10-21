#ifndef HISTORYSTACK_H
#define HISTORYSTACK_H

#include <stack>
#include <string>

class HistoryStack {
public:
    void visit(const std::string& page);
    std::string goBack();
    bool canGoBack() const;
    std::string getCurrentPage() const;

private:
    std::stack<std::string> history;
};

#endif // HISTORYSTACK_H