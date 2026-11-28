SOURCES = main.cpp ../res/glad.c
LDLIBS = -lglfw3 -lgdi32 -lfreetype
LDFLAGS = -L../res/lib
CPPFLAGS = -I../res/include -I/ucrt64/include/freetype2
OUTPUT = a

.PHONY: all
all: $(OUTPUT)

$(OUTPUT): $(SOURCES)
	$(CXX) $^ $(CPPFLAGS) $(LDFLAGS) $(LDLIBS) -o $@

.PHONY: clean
clean:
	rm -f $(OUTPUT)
