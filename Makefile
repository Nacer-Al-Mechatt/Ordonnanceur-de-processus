CC = gcc
CFLAGS = -Wall -Iinclude -O2
LDFLAGS = 
TARGET = ordonnanceur

SRC_DIR = src
POLICY_DIR = policies
EXAMPLE_DIR = examples

SRCS = $(SRC_DIR)/main.c \
       $(SRC_DIR)/config_reader.c \
       $(SRC_DIR)/scheduler_core.c

POLICIES = $(POLICY_DIR)/fifo.c \
           $(POLICY_DIR)/sjf.c \
           $(POLICY_DIR)/rr.c \
           $(POLICY_DIR)/priority.c

OBJS = $(SRCS:.c=.o) $(POLICIES:.c=.o)

all: $(TARGET)
	@echo "Compilation terminee"

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET) $(EXAMPLE_DIR)/processus.config

.PHONY: all clean run