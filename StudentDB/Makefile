CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET   = studentdb
SRCDIR   = src
DATADIR  = data

SOURCES  = $(SRCDIR)/main.cpp
HEADERS  = $(SRCDIR)/Student.h \
           $(SRCDIR)/LinkedList.h \
           $(SRCDIR)/FileIO.h \
           $(SRCDIR)/StudentManager.h

all: $(DATADIR) $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)
	@echo "Build successful! Run: ./$(TARGET)"

$(DATADIR):
	mkdir -p $(DATADIR)

clean:
	rm -f $(TARGET) $(TARGET).exe
	@echo "Cleaned."

run: all
	./$(TARGET)

windows:
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET).exe
	@echo "Windows build: $(TARGET).exe"

.PHONY: all clean run windows
