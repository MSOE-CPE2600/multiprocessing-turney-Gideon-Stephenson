CC=gcc
CFLAGS=-c -Wall -g
LDFLAGS=-ljpeg

SOURCES=mandel.c jpegrw.c
OBJECTS=$(SOURCES:.c=.o)
EXECUTABLE=mandel

DRIVER_SRC=mandelMovie.c
DRIVER_EXEC=mandelMovie

all: $(EXECUTABLE) $(DRIVER_EXEC)

$(EXECUTABLE): $(OBJECTS)
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@

$(DRIVER_EXEC): $(DRIVER_SRC)
	$(CC) $(DRIVER_SRC) -o $@

.c.o:
	$(CC) $(CFLAGS) $< -o $@
	$(CC) -MM $< > $*.d

-include $(OBJECTS:.o=.d)

clean:
	rm -rf $(OBJECTS) $(EXECUTABLE) $(DRIVER_EXEC) *.d