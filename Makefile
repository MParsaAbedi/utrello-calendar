CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -I./include -Isrc

SRCDIR = src
OBJDIR = object
BINDIR = .
EXECUTABLE = $(BINDIR)/UTrello

BUILD_DIR = build
SERVER_OBJDIR = $(BUILD_DIR)/server
UTILS_OBJDIR = $(BUILD_DIR)/utils

SOURCES := $(wildcard $(SRCDIR)/*.cpp)
OBJECTS := $(patsubst $(SRCDIR)/%.cpp, $(OBJDIR)/%.o, $(SOURCES))

SERVER_SOURCES = server/server.cpp server/route.cpp
UTILS_SOURCES = utils/template_parser.cpp utils/response.cpp utils/request.cpp utils/utilities.cpp utils/strutils.cpp

SERVER_OBJECTS = $(patsubst server/%.cpp,$(SERVER_OBJDIR)/%.o,$(SERVER_SOURCES))
UTILS_OBJECTS = $(patsubst utils/%.cpp,$(UTILS_OBJDIR)/%.o,$(UTILS_SOURCES))

all: $(OBJDIR) $(SERVER_OBJDIR) $(UTILS_OBJDIR) $(EXECUTABLE)

$(OBJDIR):
	mkdir -p $(OBJDIR)

$(SERVER_OBJDIR):
	mkdir -p $(SERVER_OBJDIR)

$(UTILS_OBJDIR):
	mkdir -p $(UTILS_OBJDIR)

$(EXECUTABLE): $(OBJECTS) $(SERVER_OBJECTS) $(UTILS_OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp $(wildcard $(SRCDIR)/*.hpp)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(SERVER_OBJDIR)/%.o: server/%.cpp server/%.hpp utils/*.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(UTILS_OBJDIR)/%.o: utils/%.cpp utils/%.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

.PHONY: all clean
clean:
	rm -rf $(BUILD_DIR) $(OBJDIR) *.o *.out $(EXECUTABLE) &> /dev/null
