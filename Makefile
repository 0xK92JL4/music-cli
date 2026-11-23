#┌─────────────────────────────────────────────────────────────────────────────┐#
#│                                                                             │#
#│  Makefile                                                 ▒▒▒▒    ▒▒▒▒      │#
#│                                                           ▒▒▒▒    ▒▒▒▒      │#
#│  By: 0xK92JL4                                                 ▒▒▒▒          │#
#│                                                             ▒▒▒▒▒▒▒▒        │#
#│  Created: 2026/11/23 14:24:30 by 0xK92JL4                   ▒▒▒▒▒▒▒▒        │#
#│  Updated: 2026/11/23 14:24:30 by 0xK92JL4                   ▒▒    ▒▒        │#
#│                                                                             │#
#└─────────────────────────────────────────────────────────────────────────────┘#

NAME := music-cli

CXX      ?= c++
CPPFLAGS += -Isrc
CXXFLAGS ?=
CXXFLAGS += -std=c++17 -Wall -Wextra
LDFLAGS  ?=
LDLIBS   += -lsqlite3

DEPFLAGS := -MMD -MP

BUILD        := build
OBJ_DIR      := $(BUILD)/obj
TEST_OBJ_DIR := $(BUILD)/test-obj
BIN          := $(BUILD)/bin/$(NAME)
TEST_BIN     := $(BUILD)/bin/$(NAME)-tests
INSTALL_DIR  := $(HOME)/.local/bin

SRCS := $(shell find src -type f -name '*.cpp' | sort)
OBJS := $(patsubst src/%.cpp,$(OBJ_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

TEST_APP_SRCS := $(filter-out src/app/main.cpp,$(SRCS))
TEST_APP_OBJS := $(patsubst src/%.cpp,$(TEST_OBJ_DIR)/src/%.o,$(TEST_APP_SRCS))
TEST_SRCS     := $(shell find tests -type f -name '*.cpp' | sort)
TEST_OBJS     := $(patsubst tests/%.cpp,$(TEST_OBJ_DIR)/tests/%.o,$(TEST_SRCS))
TEST_DEPS     := $(TEST_APP_OBJS:.o=.d) $(TEST_OBJS:.o=.d)

DOCTEST_DIR    ?= /usr/include
DOCTEST_HEADER := $(DOCTEST_DIR)/doctest/doctest.h
TEST_CPPFLAGS  := -I$(DOCTEST_DIR) -Itests
TEST_ARGS      ?=

.PHONY: all clean install test test-list check-doctest

all: $(BIN)

$(BIN): $(OBJS)
	mkdir -p $(dir $@)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(OBJ_DIR)/%.o: src/%.cpp
	mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

check-doctest:
	@test -f "$(DOCTEST_HEADER)" || { \
		echo "error: doctest header not found: $(DOCTEST_HEADER)" >&2; \
		exit 1; \
	}

$(TEST_OBJ_DIR)/src/%.o: src/%.cpp | check-doctest
	mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

$(TEST_OBJ_DIR)/tests/%.o: tests/%.cpp | check-doctest
	mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(TEST_CPPFLAGS) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

$(TEST_BIN): $(TEST_APP_OBJS) $(TEST_OBJS) | check-doctest
	mkdir -p $(dir $@)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

test: $(TEST_BIN)
	$(TEST_BIN) $(TEST_ARGS)

test-list: $(TEST_BIN)
	$(TEST_BIN) --list-test-cases

clean:
	rm -rf $(BUILD)

install: all
	mkdir -p $(INSTALL_DIR)
	install -m 755 $(BIN) $(INSTALL_DIR)/$(NAME)

-include $(DEPS) $(TEST_DEPS)
