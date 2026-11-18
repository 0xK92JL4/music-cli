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

NAME := music-cli

CXX := c++

SRC_DIR := src
OBJ_DIR := .obj
BIN_DIR := bin

CPPFLAGS += -Iinclude
CXXFLAGS += -std=c++20 -Wall -Wextra -Werror -Wpedantic -O0
LDLIBS += -lsqlite3

SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

BIN := $(BIN_DIR)/$(NAME)

.DEFAULT_GOAL := all

all: $(BIN)

$(BIN): $(OBJS) | $(BIN_DIR)
	$(CXX) $(LDFLAGS) $^ -o $@ $(LDLIBS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(OBJ_DIR) $(BIN_DIR):
	mkdir -p $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -rf $(BIN_DIR)

re: fclean all

-include $(DEPS)

.PHONY: all clean fclean re

