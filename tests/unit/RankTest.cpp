#include "core/MusicError.h"
#include "core/Rank.h"

#include <doctest/doctest.h>

TEST_SUITE("Ranks")
{
    TEST_CASE("all exposes the five ranks in descending order")
    {
        const auto &ranks = Ranks::all();

        REQUIRE(ranks.size() == 5);
        CHECK(ranks[0] == Rank::SS);
        CHECK(ranks[1] == Rank::S);
        CHECK(ranks[2] == Rank::A);
        CHECK(ranks[3] == Rank::B);
        CHECK(ranks[4] == Rank::C);
    }

    TEST_CASE("parse accepts rank names without case sensitivity")
    {
        CHECK(Ranks::parse("SS") == Rank::SS);
        CHECK(Ranks::parse("s") == Rank::S);
        CHECK(Ranks::parse("a") == Rank::A);
        CHECK(Ranks::parse("B") == Rank::B);
        CHECK(Ranks::parse("c") == Rank::C);
    }

    TEST_CASE("toString returns the canonical rank name")
    {
        CHECK(Ranks::toString(Rank::SS) == "SS");
        CHECK(Ranks::toString(Rank::S) == "S");
        CHECK(Ranks::toString(Rank::A) == "A");
        CHECK(Ranks::toString(Rank::B) == "B");
        CHECK(Ranks::toString(Rank::C) == "C");
    }

    TEST_CASE("parse rejects unknown rank names")
    {
        CHECK_THROWS_AS(Ranks::parse("D"), MusicError);
        CHECK_THROWS_AS(Ranks::parse(""), MusicError);
    }

    TEST_CASE("isAtLeast follows the rank ordering")
    {
        CHECK(Ranks::isAtLeast(Rank::SS, Rank::SS));
        CHECK(Ranks::isAtLeast(Rank::SS, Rank::C));
        CHECK(Ranks::isAtLeast(Rank::A, Rank::B));
        CHECK_FALSE(Ranks::isAtLeast(Rank::C, Rank::A));
    }
}
