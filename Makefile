FLAGS = -MMD -g #MMD - generates .d containing headers
#g generate debug info, for memory checkss
LIBS = -lncursesw -lm #...w for russian letters; math

SRC = $(wildcard src/*.c) #wildcard - find all
OBJ = $(patsubst src/%.c,build/%.o,$(SRC)) #all .o with .c names

roguelike: $(OBJ)
	gcc $(OBJ) -o $@ $(LIBS)

build/%.o: src/%.c
	mkdir -p build
	gcc $(FLAGS) -c $< -o $@ #$@ - target; $< - first dependency

-include $(OBJ:.o=.d) #tells Make to read headers
#- skip missing

clean:
	rm -f $(OBJ) $(OBJ:.o=.d) ./build -r roguelike