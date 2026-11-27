#pragma once
#include <string>

class ICommand {
public:
    virtual ~ICommand() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
};

class EditMessageTextCommand : public ICommand {
public:
    EditMessageTextCommand(std::string& target, std::string newText);
    void execute() override;
    void undo() override;

private:
    std::string& target_;
    std::string prevText_;
    std::string newText_;
};