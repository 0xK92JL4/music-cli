#pragma once

#include "commands/Command.h"
#include "services/Scanner.h"

class ScanCommand : public Command
{
    private:
        static void printDiff(const ScanDiff &diff);
        static int applyAdditionsOnly(Context &context, Scanner &scanner, const ScanDiff &diff);

    public:
        std::string name() const override;
        std::string syntax() const override;
        std::string description() const override;
        std::vector<std::string> flags() const override;
        int execute(Context &context, const Args &args) override;
};
