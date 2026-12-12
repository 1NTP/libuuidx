CC ?= cc
AR ?= ar
CFLAGS ?= -O2 -Wall -Wextra -std=c11
CPPFLAGS ?= -Iinclude
ARFLAGS = rcs

BUILD_DIR := build
OBJECT := $(BUILD_DIR)/uuidx.o
STATIC_LIBRARY := $(BUILD_DIR)/libuuidx.a
SHARED_LIBRARY := $(BUILD_DIR)/libuuidx.so
TEST := $(BUILD_DIR)/test
RUNTIME := $(BUILD_DIR)/runtime

.PHONY: all test clean

all: $(STATIC_LIBRARY) $(SHARED_LIBRARY) $(TEST) $(RUNTIME)

$(BUILD_DIR):
	mkdir -p $@

$(OBJECT): src/uuidx.c include/uuidx.h | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -fPIC -c $< -o $@

$(STATIC_LIBRARY): $(OBJECT)
	rm -f $@.tmp
	$(AR) $(ARFLAGS) $@.tmp $<
	mv -f $@.tmp $@

$(SHARED_LIBRARY): $(OBJECT)
	$(CC) -shared -o $@ $<

$(TEST): tests/test.c $(STATIC_LIBRARY) include/uuidx.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(STATIC_LIBRARY) -o $@

$(RUNTIME): examples/runtime.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< -ldl -o $@

test: $(TEST)
	./$(TEST)

clean:
	rm -f $(OBJECT) $(STATIC_LIBRARY) $(SHARED_LIBRARY) $(TEST) $(RUNTIME)
