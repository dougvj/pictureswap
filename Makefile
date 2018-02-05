LDFLAGS=`sdl2-config --cflags --libs` -lSDL2_image -lm
CFLAGS= -MMD -g `sdl2-config --cflags --libs`  
EXECUTABLE=pictureswap

SRC=$(wildcard *.c)

OBJECTS=$(SRC:%.c=%.o)


$(EXECUTABLE): $(OBJECTS)
	$(CC) $^ $(LDFLAGS) -o $@

rpi: CFLAGS += -D RPI
rpi: $(EXECUTABLE)

clean:
	-rm *.o $(EXECUTABLE) *.d
-include $(SRC:%.c:%.d)

