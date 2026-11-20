#pragma once

#include "commands/Command.h"
#include "core/Song.h"

class GetCommand : public Command
{
    private:
        static void printTable(const std::vector<Song> &songs);

    public:
        std::string name() const override;
        std::string usage() const override;
        std::vector<std::string> flags() const override;
        int execute(Context &context, const Args &args) override;
};
