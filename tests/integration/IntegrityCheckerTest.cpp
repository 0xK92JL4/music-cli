#include "db/Database.h"
#include "db/SongRepository.h"
#include "library/Library.h"
#include "services/IntegrityChecker.h"

#include <doctest/doctest.h>

#include "support/TempDir.h"

TEST_SUITE("IntegrityChecker integration")
{
    TEST_CASE("full check reports duplicate, misplaced, missing and untracked songs")
    {
        TestSupport::TempDir tempDir;
        const auto root = tempDir.path() / "music";
        TestSupport::writeFile(root / "A" / "duplicate.mp3");
        TestSupport::writeFile(root / "S" / "duplicate.mp3");
        TestSupport::writeFile(root / "A" / "misplaced.mp3");
        TestSupport::writeFile(root / "S" / "good.mp3");
        TestSupport::writeFile(root / "B" / "untracked.mp3");

        Database database((tempDir.path() / "library.sqlite3").string());
        SongRepository songs(database);
        songs.insert("duplicate.mp3", Rank::A);
        songs.insert("misplaced.mp3", Rank::B);
        songs.insert("missing.mp3", Rank::C);
        songs.insert("good.mp3", Rank::S);
        const Library library(root.string());
        const IntegrityChecker checker(songs, library);

        const Report report = checker.run(CheckMode::Full);

        CHECK(report.songCount == 4);
        CHECK(report.count(IssueKind::Duplicate) == 1);
        CHECK(report.count(IssueKind::Misplaced) == 1);
        CHECK(report.count(IssueKind::Missing) == 1);
        CHECK(report.count(IssueKind::Untracked) == 1);
        CHECK_FALSE(report.ok());
    }

    TEST_CASE("scan check omits missing and untracked errors")
    {
        TestSupport::TempDir tempDir;
        const auto root = tempDir.path() / "music";
        TestSupport::writeFile(root / "A" / "misplaced.mp3");
        TestSupport::writeFile(root / "B" / "untracked.mp3");

        Database database((tempDir.path() / "library.sqlite3").string());
        SongRepository songs(database);
        songs.insert("misplaced.mp3", Rank::S);
        songs.insert("missing.mp3", Rank::C);
        const Library library(root.string());
        const IntegrityChecker checker(songs, library);

        const Report report = checker.run(CheckMode::Scan);

        CHECK(report.count(IssueKind::Misplaced) == 1);
        CHECK(report.count(IssueKind::Missing) == 0);
        CHECK(report.count(IssueKind::Untracked) == 0);
    }
}
