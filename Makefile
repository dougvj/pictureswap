LDFLAGS=-lSDL2 -lSDL2_image
CFLAGS= -MMD -g 
EXECUTABLE=pictureswap



SRC=$(wildcard *.c)

OBJECTS=$(SRC:%.c=%.o)

$(EXECUTABLE): $(OBJECTS)
	$(CC) $^ $(LDFLAGS) -o $@

clean:
	-rm *.o $(EXECUTABLE) *.d
-include $(SRC:%.c:%.d)
