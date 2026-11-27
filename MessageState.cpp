#include "MessageState.h"
#include "Database.h"

void CreatedState::send(IMessageContext& ctx) {
    ctx.transition("Sent", std::make_unique<SentState>());
}

void CreatedState::fail(IMessageContext& ctx) {
    ctx.transition("DeliveryFailed", std::make_unique<DeliveryFailedState>());
}

void SentState::deliver(IMessageContext& ctx) {
    ctx.transition("Delivered", std::make_unique<DeliveredState>());
}

void SentState::fail(IMessageContext& ctx) {
    ctx.transition("DeliveryFailed", std::make_unique<DeliveryFailedState>());
}

void DeliveryFailedState::send(IMessageContext& ctx) {
    ctx.transition("Sent", std::make_unique<SentState>());
}