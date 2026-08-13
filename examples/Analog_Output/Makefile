# Makefile for Analog Output Example Tutorial

CC      ?= gcc
CFLAGS  = -Wall -Wextra -O2 -I/usr/local/include -I../../ -I/opt/etherlab/include
LDFLAGS = -L/usr/local/lib -L../../ -lecat_api -L/opt/etherlab/lib -Wl,-rpath,/opt/etherlab/lib -lethercat -lpthread -lm

TARGET = analog_output_demo

all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) main.c $(LDFLAGS) -o $@
	@echo "[SUCCESS] Compiled $(TARGET)!"

clean:
	rm -f $(TARGET) *.o

.PHONY: all clean
