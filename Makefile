CC := gcc
CFLAGS := -Wall -Wextra -O2 -Iinclude

SRC_DIR := src
BUILD_DIR := build
OBJ_DIR := $(BUILD_DIR)/obj

SRCS := $(wildcard $(SRC_DIR)/*.c) main.c
OBJS := $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

PLUGIN_SRCS := $(wildcard plugins/*/*.c)
PLUGIN_OBJS := $(PLUGIN_SRCS:%.c=$(OBJ_DIR)/%.o)

TARGET := $(BUILD_DIR)/sh

all: $(TARGET)

$(TARGET): $(OBJS) $(PLUGIN_OBJS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean