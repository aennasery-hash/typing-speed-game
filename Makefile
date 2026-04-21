CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -pedantic -O2 -Isrc

SRC_DIR := src
BUILD_DIR := build
SOURCES := $(wildcard $(SRC_DIR)/*.c)
OBJECTS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SOURCES))

TARGET := typing_speed_game
LIBS :=
LDFLAGS :=

ifeq ($(OS),Windows_NT)
    TARGET := typing_speed_game.exe
    BUNDLED_RAYLIB := ../zombie-survival-game/raylib-3.7/raylib-3.7.0_win32_mingw-w64

    ifeq ($(strip $(RAYLIB_ROOT)),)
        ifneq ($(wildcard $(BUNDLED_RAYLIB)/include/raylib.h),)
            RAYLIB_ROOT := $(BUNDLED_RAYLIB)
            ifeq ($(strip $(RAYLIB_LIB)),)
                RAYLIB_LIB := -lraylibdll
            endif
        endif
    endif

    ifneq ($(RAYLIB_ROOT),)
        CFLAGS += -I$(RAYLIB_ROOT)/include
        LDFLAGS += -L$(RAYLIB_ROOT)/lib
    endif

    ifeq ($(strip $(RAYLIB_LIB)),)
        RAYLIB_LIB := -lraylib
    endif

    LIBS := $(RAYLIB_LIB) -lopengl32 -lgdi32 -lwinmm -lm
else
    PKG_CFLAGS := $(shell pkg-config --cflags raylib 2>/dev/null)
    PKG_LIBS := $(shell pkg-config --libs raylib 2>/dev/null)

    CFLAGS += $(PKG_CFLAGS)

    ifeq ($(strip $(PKG_LIBS)),)
        UNAME_S := $(shell uname -s)
        ifeq ($(UNAME_S),Darwin)
            LIBS := -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo -lm
        else
            LIBS := -lraylib -lm -lpthread -ldl -lrt -lX11
        endif
    else
        LIBS := $(PKG_LIBS) -lm
    endif
endif

.PHONY: all clean run

all: $(TARGET)

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@ $(LDFLAGS) $(LIBS)
	@echo "Build complete: $(TARGET)"

run: $(TARGET)
	./$(TARGET)

clean:
	@rm -rf $(BUILD_DIR) $(TARGET)
	@echo "Clean complete"
