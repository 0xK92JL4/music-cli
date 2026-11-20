#include "commands/CheckCommand.h"

#include "commands/ReportPrinter.h"
#include "services/IntegrityChecker.h"

std::string CheckCommand::name() const
{
    return "check";
}

std::string CheckCommand::syntax() const
{
    return "check";
}

std::string CheckCommand::description() const
{
    return "verify the database against the files on disk";
}

std::vector<std::string> CheckCommand::flags() const
{
    return {};
}

int CheckCommand::execute(Context &context, const Args &)
{
    IntegrityChecker checker(context.songs(), context.library());
    Report report = checker.run(CheckMode::Full);

    ReportPrinter::print(report);
    return report.ok() ? 0 : 1;
}
