#pragma once

#include "commands/Command.h"

class OrganizeCommand : public Command
{
    public:
        std::string name() const override;
        std::string usage() const override;
        std::vector<std::string> flags() const override;
        int execute(Context &context, const Args &args) override;
};
