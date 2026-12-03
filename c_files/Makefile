CC = gcc
SRCS = klotski_test.c graph_find.h graph_find.c
INCLUDES = -Iincludes
LIBS = -lm
TARGET = klotski
CFLAGS = -O3 -Wall -g

$(TARGET): $(SRCS)
	$(CC) $(SRCS) $(CFLAGS) $(INCLUDES) $(LIBS) -o $(TARGET) $(FLAGS)
 
cl:
	rm -f $(TARGET)
 
.PHONY: clean
