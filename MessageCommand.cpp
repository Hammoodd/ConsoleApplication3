#include "MessageCommand.h"

EditMessageTextCommand::EditMessageTextCommand(std::string& target, std::string newText)
    : target_(target), prevText_(target), newText_(std::move(newText)) {
}

void EditMessageTextCommand::execute() {
    target_ = newText_;
}

void EditMessageTextCommand::undo() {
    target_ = prevText_;
}