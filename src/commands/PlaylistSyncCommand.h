#pragma once

#include "commands/Command.h"

class PlaylistSyncCommand : public Command
{
    private:
        static void sync(Context &context);

    public:
        std::string name() const override;
        std::string syntax() const override;
        std::string description() const override;
        std::vector<std::string> flags() const override;
        int execute(Context &context, const Args &args) override;

        // For scan and rank: sync after they changed the DB. A failure says the DB change
        // went through and how to retry.
        static void refresh(Context &context);
};
