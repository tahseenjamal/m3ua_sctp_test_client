
# 🛠 Makefile

```makefile
CC = gcc
CFLAGS = -O2 -Wall
LDFLAGS = -lsctp

TARGET = m3ua_client
SRC = main.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET)
````
