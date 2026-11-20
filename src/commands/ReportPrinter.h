#pragma once

#include "services/Report.h"

#include <string>
#include <vector>

// Shared by every command that shows a Report (check, scan, run).
class ReportPrinter
{
    private:
        ReportPrinter() = delete;

        static std::string summary(const Report &report);

    public:
        static void print(const Report &report);   // capped lists, then PASSED / FAILED
        static void printWarnings(const Report &report);
        static void printWarnings(const std::vector<std::string> &warnings); // capped
        static std::string hint(const Report &report); // what to run next, "" if nothing helps
};
