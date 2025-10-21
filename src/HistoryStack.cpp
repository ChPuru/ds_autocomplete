#include "HistoryStack.h"

void HistoryStack::visit(const std::string& page) {
    history.push(page);
}

std::string HistoryStack::goBack() {
    if (history.size() > 1) {
        history.pop();
        return history.top();
    }
    return getCurrentPage();
}

bool HistoryStack::canGoBack() const {
    return history.size() > 1;
}

std::string HistoryStack::getCurrentPage() const {
    if (history.empty()) {
        return "Home";
    }
    return history.top();
}