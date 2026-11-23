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
LDLIBS   += -lsqlite3 -lutf8proc

DEPFLAGS := -MMD -MP

BUILD       := build
OBJ_DIR     := $(BUILD)/obj
BIN         := $(BUILD)/bin/$(NAME)
INSTALL_DIR := $(HOME)/.local/bin

SRCS := $(shell find src -type f -name '*.cpp' | sort)
OBJS := $(patsubst src/%.cpp,$(OBJ_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

.PHONY: all clean fclean re install test test-list clean-tests

all: $(BIN)

$(BIN): $(OBJS)
	mkdir -p $(dir $@)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(OBJ_DIR)/%.o: src/%.cpp
	mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

test:
	$(MAKE) -f tests/Makefile test \
		BUILD="$(BUILD)" \
		CXX="$(CXX)" \
		CPPFLAGS="$(CPPFLAGS)" \
		CXXFLAGS="$(CXXFLAGS)" \
		LDFLAGS="$(LDFLAGS)" \
		LDLIBS="$(LDLIBS)" \
		DOCTEST_DIR="$(DOCTEST_DIR)" \
		TEST_ARGS="$(TEST_ARGS)"

test-list:
	$(MAKE) -f tests/Makefile test-list \
		BUILD="$(BUILD)" \
		CXX="$(CXX)" \
		CPPFLAGS="$(CPPFLAGS)" \
		CXXFLAGS="$(CXXFLAGS)" \
		LDFLAGS="$(LDFLAGS)" \
		LDLIBS="$(LDLIBS)" \
		DOCTEST_DIR="$(DOCTEST_DIR)"

clean-tests:
	$(MAKE) -f tests/Makefile clean BUILD="$(BUILD)"

clean:
	rm -rf $(BUILD)

fclean: clean

re: fclean all

install: all
	mkdir -p $(INSTALL_DIR)
	install -m 755 $(BIN) $(INSTALL_DIR)/$(NAME)

-include $(DEPS)
