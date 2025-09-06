CC=g++

MODE=DEBUG
#MODE=RELEASE

FILES=main.o strings_and_words.o
TARGET=tets_1

ifeq ($(MODE),DEBUG)
FLAGS=-Iinclude -O0 -Wshadow -Winit-self -Wredundant-decls -Wcast-align -Wundef -Wfloat-equal -Winline -Wunreachable-code -Wmissing-declarations -Wmissing-include-dirs -Wswitch-enum -Wswitch-default -Weffc++ -Wmain -Wextra -Wall -g -pipe -fexceptions -Wcast-qual -Wconversion -Wctor-dtor-privacy -Wempty-body -Wformat-security -Wformat=2 -Wignored-qualifiers -Wlogical-op -Wmissing-field-initializers -Wnon-virtual-dtor -Woverloaded-virtual -Wpointer-arith -Wsign-promo -Wstack-usage=40000 -Wstrict-aliasing -Wstrict-null-sentinel -Wtype-limits -Wwrite-strings -D_DEBUG -D_EJUDGE_CLIENT_SIDE -D_EJC
SANITIZERS=-fsanitize=address -fsanitize=undefined -fno-sanitize-recover=all -fsanitize=float-divide-by-zero -fsanitize=float-cast-overflow -fno-sanitize=null -fno-sanitize=alignment
else
FLAGS=-Iinclude -DNDEBUG -O3 #-fno-inline
SANITIZERS=
endif

COMPILATION=$(FLAGS) $(SANITIZERS)

PATCHED_FILES = $(addprefix build/, $(FILES))

all: prepare $(TARGET)

prepare:
	mkdir -p build

$(TARGET): $(FILES)
	@echo "Linling..."
	@$(CC) $(COMPILATION) $(PATCHED_FILES) -o $(TARGET) 

main.o: src/main.cpp
	@$(CC) -c $(COMPILATION) src/main.cpp -o build/main.o

strings_and_words.o: src/strings_and_words.cpp
	@$(CC) -c $(COMPILATION) src/strings_and_words.cpp -o build/strings_and_words.o

clean:
	rm -rf $(TARGET)