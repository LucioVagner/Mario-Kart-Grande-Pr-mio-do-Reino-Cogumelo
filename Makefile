CC ?= cc
CPPFLAGS += -Iinclude
CFLAGS ?= -Wall -Wextra -Wpedantic -std=c11 -O2
TARGET = mario_kart_gp
ifeq ($(OS),Windows_NT)
TARGET = mario_kart_gp.exe
endif

SRCS = $(wildcard src/*.c)
OBJS = $(patsubst src/%.c,obj/%.o,$(SRCS))
CORE = $(filter-out obj/main.o,$(OBJS))

.PHONY: all run test clean
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(OBJS) $(LDLIBS)

obj/%.o: src/%.c | obj
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@
obj:
	mkdir -p obj
obj/test_core: tests/test_core.c $(CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ $^ $(LDLIBS)
test: $(TARGET) obj/test_core
	./obj/test_core
	printf '0\n' | ./$(TARGET) >/dev/null
	./$(TARGET) </dev/null >/dev/null
run: $(TARGET)
	./$(TARGET)
clean:
	rm -rf obj $(TARGET)
-include $(OBJS:.o=.d)
