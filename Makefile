CC       := gcc
CPPFLAGS := -Iinclude -MMD -MP
CFLAGS   := -std=c17 -Wall -Wextra -Werror -pedantic
LDFLAGS  :=
LDLIBS   :=

# Mode : debug par défaut, ou release via "make re MODE=release"
MODE ?= debug
ifeq ($(MODE),release)
	CFLAGS  += -O2 -DNDEBUG
else
	CFLAGS  += -g -O0 -fsanitize=address,undefined
	LDFLAGS += -fsanitize=address,undefined
endif

SRC_DIR   := src
BUILD_DIR := build
TARGET    := $(BUILD_DIR)/test_list

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

.PHONY: all test clean re

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CC) $(LDFLAGS) $^ -o $@ $(LDLIBS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

test: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)

re: clean all

-include $(DEPS)