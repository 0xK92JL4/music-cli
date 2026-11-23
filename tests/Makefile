#┌─────────────────────────────────────────────────────────────────────────────┐#
#│                                                                             │#
#│  Makefile                                                 ▒▒▒▒    ▒▒▒▒      │#
#│                                                           ▒▒▒▒    ▒▒▒▒      │#
#│  By: 0xK92JL4                                                 ▒▒▒▒          │#
#│                                                             ▒▒▒▒▒▒▒▒        │#
#│  Created: 2026/11/23 21:24:36 by 0xK92JL4                   ▒▒▒▒▒▒▒▒        │#
#│  Updated: 2026/11/23 21:24:36 by 0xK92JL4                   ▒▒    ▒▒        │#
#│                                                                             │#
#└─────────────────────────────────────────────────────────────────────────────┘#

CXX      ?= c++
CPPFLAGS ?=
CXXFLAGS ?= -std=c++17 -Wall -Wextra
LDFLAGS  ?=
LDLIBS   ?= -lsqlite3
DEPFLAGS := -MMD -MP

BUILD    ?= build
TEST_OBJ := $(BUILD)/test-obj
TEST_BIN := $(BUILD)/bin/music-cli-tests

DOCTEST_DIR    ?= /usr/include
DOCTEST_HEADER := $(DOCTEST_DIR)/doctest/doctest.h

TEST_CPPFLAGS := $(CPPFLAGS) -Itests -Isrc -I$(DOCTEST_DIR)
TEST_ARGS     ?=

APP_SRCS := $(shell find src -type f -name '*.cpp' \
	! -path 'src/app/main.cpp' | sort)

APP_OBJS  := $(patsubst src/%.cpp,$(TEST_OBJ)/src/%.o,$(APP_SRCS))
TEST_SRCS := $(shell find tests -type f -name '*.cpp' | sort)
TEST_OBJS := $(patsubst tests/%.cpp,$(TEST_OBJ)/tests/%.o,$(TEST_SRCS))
TEST_DEPS := $(APP_OBJS:.o=.d) $(TEST_OBJS:.o=.d)

.PHONY: all test test-list clean check-doctest

all: $(TEST_BIN)

check-doctest:
	@test -f "$(DOCTEST_HEADER)" || { \
		echo "error: doctest not found: $(DOCTEST_HEADER)" >&2; \
		echo "Install doctest or set DOCTEST_DIR." >&2; \
		exit 1; \
	}

$(TEST_OBJ)/src/%.o: src/%.cpp | check-doctest
	mkdir -p $(dir $@)
	$(CXX) $(TEST_CPPFLAGS) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

$(TEST_OBJ)/tests/%.o: tests/%.cpp | check-doctest
	mkdir -p $(dir $@)
	$(CXX) $(TEST_CPPFLAGS) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

$(TEST_BIN): $(APP_OBJS) $(TEST_OBJS)
	mkdir -p $(dir $@)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

test: $(TEST_BIN)
	./$(TEST_BIN) $(TEST_ARGS)

test-list: $(TEST_BIN)
	./$(TEST_BIN) --list-test-cases

clean:
	rm -rf $(TEST_OBJ) $(TEST_BIN)

-include $(TEST_DEPS)
