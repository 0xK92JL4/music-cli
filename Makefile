#┌─────────────────────────────────────────────────────────────────────────────┐#
#│                                                                             │#
#│  Makefile                                                 ▒▒▒▒    ▒▒▒▒      │#
#│                                                           ▒▒▒▒    ▒▒▒▒      │#
#│  By: 0xK92JL4                                                 ▒▒▒▒          │#
#│                                                             ▒▒▒▒▒▒▒▒        │#
#│  Created: 2026/11/16 21:42:43 by 0xK92JL4                   ▒▒▒▒▒▒▒▒        │#
#│  Updated: 2026/11/16 21:42:43 by 0xK92JL4                   ▒▒    ▒▒        │#
#│                                                                             │#
#└─────────────────────────────────────────────────────────────────────────────┘#

NAME     := music-cli

CXX      := c++
CXXFLAGS := -std=c++17 -Wall -Wextra -MMD -MP -Isrc
LDLIBS   := -lsqlite3 -lutf8proc

BUILD       := build
OBJ_DIR     := $(BUILD)/obj
BIN         := $(BUILD)/bin/$(NAME)
INSTALL_DIR := $(HOME)/.local/bin

SRCS := $(wildcard src/*/*.cpp)
OBJS := $(SRCS:src/%.cpp=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

.PHONY: all clean install

all: $(BIN)

$(BIN): $(OBJS)
	mkdir -p $(dir $@)
	$(CXX) $(OBJS) $(LDLIBS) -o $@

$(OBJ_DIR)/%.o: src/%.cpp
	mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD)

install: all
	mkdir -p $(INSTALL_DIR)
	install -m 755 $(BIN) $(INSTALL_DIR)/$(NAME)

-include $(DEPS)
