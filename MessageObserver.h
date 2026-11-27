#pragma once
#pragma once
#include <memory>
#include <string>
#include <vector>

enum class MessageEventType { Created, DeliveryStatusChanged };

struct MessageEvent {
    MessageEventType type;
    int messageId;
    std::string detail;
};

class IMessageObserver {
public:
    virtual ~IMessageObserver() = default;
    virtual void onEvent(const MessageEvent& event) = 0;
};

class MessageEventBus {
public:
    void subscribe(const std::shared_ptr<IMessageObserver>& observer);
    void unsubscribe(const std::shared_ptr<IMessageObserver>& observer);
    void notify(const MessageEvent& event);

private:
    std::vector<std::weak_ptr<IMessageObserver>> observers_;
};

class MessageCounterObserver : public IMessageObserver {
public:
    int count() const;
    void onEvent(const MessageEvent& event) override;

private:
    int count_ = 0;
};

class MessageJournalObserver : public IMessageObserver {
public:
    void onEvent(const MessageEvent& event) override;
};