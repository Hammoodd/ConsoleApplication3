#pragma once
#include <memory>
#include <stdexcept>
#include <string>
#include "Database.h"

class IMessageState {
public:
    virtual ~IMessageState() = default;
    virtual std::string name() const = 0;
    virtual void send(class IMessageContext& ctx) = 0;
    virtual void deliver(class IMessageContext& ctx) = 0;
    virtual void fail(class IMessageContext& ctx) = 0;
};

class IMessageContext {
public:
    virtual ~IMessageContext() = default;
    virtual void transition(const std::string& nextStatus, std::unique_ptr<IMessageState> nextState) = 0;
};

template <typename Storage>
class MessageContext : public IMessageContext {
public:
    MessageContext(Storage& storage, int messageId, const std::string& initialStatus, std::unique_ptr<IMessageState> state)
        : storage_(storage), messageId_(messageId), currentStatus_(initialStatus), state_(std::move(state)) {
    }

    void transition(const std::string& nextStatus, std::unique_ptr<IMessageState> nextState) override {
        storage_.transaction([&]() {
            storage_.insert(MessageStatusHistory{
                0, messageId_, currentStatus_, nextStatus, "2026-11-27 21:30"
                });
            currentStatus_ = nextStatus;
            if (nextState) {
                state_ = std::move(nextState);
            }
            return true;
            });
    }

    const std::string& status() const { return currentStatus_; }
    void send() { state_->send(*this); }
    void deliver() { state_->deliver(*this); }
    void fail() { state_->fail(*this); }

private:
    Storage& storage_;
    int messageId_;
    std::string currentStatus_;
    std::unique_ptr<IMessageState> state_;
};

class DeliveredState : public IMessageState {
public:
    std::string name() const override { return "Delivered"; }
    void send(IMessageContext&) override { throw std::logic_error("Already delivered"); }
    void deliver(IMessageContext&) override { throw std::logic_error("Already delivered"); }
    void fail(IMessageContext&) override { throw std::logic_error("Cannot fail delivered message"); }
};

class DeliveryFailedState : public IMessageState {
public:
    std::string name() const override { return "DeliveryFailed"; }
    void send(IMessageContext& ctx) override;
    void deliver(IMessageContext&) override { throw std::logic_error("Must resend first"); }
    void fail(IMessageContext&) override { throw std::logic_error("Already failed"); }
};

class SentState : public IMessageState {
public:
    std::string name() const override { return "Sent"; }
    void send(IMessageContext&) override { throw std::logic_error("Already sent"); }
    void deliver(IMessageContext& ctx) override;
    void fail(IMessageContext& ctx) override;
};

class CreatedState : public IMessageState {
public:
    std::string name() const override { return "Created"; }
    void send(IMessageContext& ctx) override;
    void deliver(IMessageContext&) override { throw std::logic_error("Cannot deliver before sending"); }
    void fail(IMessageContext& ctx) override;
};