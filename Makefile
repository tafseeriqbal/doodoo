CXX=g++
CXXFLAGS=-std=c++17 -Wall -Wextra -g
LDFLAGS = -lncurses

SRC = src/todo.cpp src/calendar.cpp src/view.cpp
OUT = doodoo

PREFIX = /usr/local/bin

all: $(OUT)

$(OUT): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) $(LDFLAGS) -o $(OUT)

install: $(OUT)
	@echo "Installing doodoo to $(PREFIX)"
	sudo cp $(OUT) $(PREFIX)
	@echo "Installation complete! You can now doodoo anywhere ;)"

uninstall:
	@echo "Cleaning doodoo from $(PREFIX)"
	sudo rm -f $(PREFIX)/$(OUT)
	@echo "Doodoo uninstalled :("

clean:
	rm -f $(OUT)
