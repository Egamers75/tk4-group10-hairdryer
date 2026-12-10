CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = hairdryer
SRCS = main.c dryer_core.c controls.c operation.c safety_history.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe