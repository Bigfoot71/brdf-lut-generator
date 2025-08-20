CXX := g++
CXXFLAGS := -std=c++17 -Wall -O3 -march=native -fopenmp
LDFLAGS := -fopenmp -lm

SRCDIR := source
OBJDIR := obj
BINDIR := bin
TARGET := $(BINDIR)/brdf_generator

SOURCES := $(SRCDIR)/main.cpp
OBJECTS := $(OBJDIR)/main.o

all: $(TARGET)

$(OBJDIR):
	mkdir -p $(OBJDIR)

$(BINDIR):
	mkdir -p $(BINDIR)

$(TARGET): $(OBJECTS) | $(BINDIR)
	$(CXX) $(OBJECTS) $(LDFLAGS) -o $@

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -I$(SRCDIR) -c $< -o $@

clean:
	rm -rf $(OBJDIR) $(BINDIR)

.PHONY: all clean
