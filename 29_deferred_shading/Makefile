SOURCES = main.cpp ../res/glad.c
LDLIBS = -lglfw3 -lgdi32 -lassimp
LDFLAGS = -L../res/lib
CPPFLAGS = -I../res/include
OUTPUT = a

.PHONY: all
all: $(OUTPUT)

$(OUTPUT): $(SOURCES)
	$(CXX) $^ $(CPPFLAGS) $(LDFLAGS) $(LDLIBS) -o $@

.PHONY: clean
clean:
	rm -f $(OUTPUT)
