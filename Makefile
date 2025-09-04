# -------- Einstellungen --------
CC       := gcc
CFLAGS   := -std=c11 -Wall -Wextra -Wpedantic -O2 -Iinclude -MMD -MP
LDFLAGS  :=

BIN_DIR   := bin
BUILD_DIR := build
SRC_DIR   := src
INC_DIR   := include

# -------- Dateien / Ziele --------
APP_NAME := testing
APP      := $(BIN_DIR)/$(APP_NAME)

APP_SRC  := testing.c
LIB_SRC  := $(wildcard $(SRC_DIR)/*.c)

APP_OBJ  := $(BUILD_DIR)/$(APP_SRC:.c=.o)
LIB_OBJS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(LIB_SRC))
OBJS     := $(APP_OBJ) $(LIB_OBJS)

DEPS     := $(OBJS:.o=.d)

# -------- Default --------
.PHONY: all
all: $(APP)

# -------- Link-Schritt --------
$(APP): $(OBJS) | $(BIN_DIR)
	$(CC) $(OBJS) $(LDFLAGS) -o $@

# -------- Compile-Regeln --------
# Root-Quellen (z. B. testing.c)
$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# src/-Quellen (z. B. src/hashmap.c)
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# -------- Verzeichnisse --------
$(BIN_DIR) $(BUILD_DIR):
	mkdir -p $@

# -------- Abhängigkeiten einbinden --------
-include $(DEPS)

# -------- Komfort-Targets --------
.PHONY: run clean rebuild
run: $(APP)
	./$(APP)

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

rebuild: clean all
