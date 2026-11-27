#include "MessageObserver.h"
#include <algorithm>
#include <iostream>

void MessageEventBus::subscribe(const std::shared_ptr<IMessageObserver>& observer) {
    observers_.push_back(observer);
}

void MessageEventBus::unsubscribe(const std::shared_ptr<IMessageObserver>& observer) {
    std::erase_if(observers_, [&](const std::weak_ptr<IMessageObserver>& weak) {
        auto shared = weak.lock();
        return !shared || shared == observer;
        });
}

void MessageEventBus::notify(const MessageEvent& event) {
    std::erase_if(observers_, [](const std::weak_ptr<IMessageObserver>& weak) {
        return weak.expired();
        });
    for (const auto& weak : observers_) {
        if (auto shared = weak.lock()) {
            shared->onEvent(event);
        }
    }
}

int MessageCounterObserver::count() const {
    return count_;
}

void MessageCounterObserver::onEvent(const MessageEvent& event) {
    if (event.type == MessageEventType::Created) {
        ++count_;
    }
}

void MessageJournalObserver::onEvent(const MessageEvent& event) {
    std::cout << "[Journal] msg #" << event.messageId << " -> " << event.detail << '\n';
}