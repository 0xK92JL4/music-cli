#pragma once

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

// Declared in priority order: it is also the order errors are listed in.
enum class IssueKind
{
    Duplicate, // same filename in 2+ rank folders
    Misplaced, // file sits in a folder that differs from its DB rank
    Missing,   // DB entry with no file in any rank folder
    Untracked  // mp3 in a rank folder that is not in the DB
};

struct Issue
{
    IssueKind kind;
    std::string message;
};

// Result of an integrity check. Pure data: the caller decides how to print it.
struct Report
{
    std::size_t songCount = 0; // DB entries examined
    std::vector<Issue> errors;
    std::vector<std::string> warnings;

    bool ok() const
    {
        return errors.empty();
    }

    std::size_t count(IssueKind kind) const
    {
        return std::count_if(errors.begin(), errors.end(),
            [kind](const Issue &issue)
            {
                return issue.kind == kind;
            });
    }
};
