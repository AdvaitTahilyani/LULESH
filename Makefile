# Makefile for LULESH 2.0 Charm++ Version
# 
# This makefile builds the Charm++ version of LULESH 2.0

CHARM_DIR = $(HOME)/charm
CHARMC = $(CHARM_DIR)/bin/charmc

# Target executable
TARGET = lulesh

# Source files
SOURCES = lulesh.C lulesh-init.C lulesh-compute.C lulesh-util.C lulesh-hourglass.C
OBJECTS = $(SOURCES:.C=.o)

# Charm++ interface file
INTERFACE = lulesh.ci

# Compiler flags
CXXFLAGS = -O0 -g -Wall -DUSE_MPI=0
LDFLAGS = -O0 -g -language charm++ -module CommonLBs

# Default target
all: $(TARGET)

# Build the executable
$(TARGET): $(OBJECTS)
	$(CHARMC) $(LDFLAGS) -o $@ $(OBJECTS)

# Build object files
%.o: %.C lulesh.h lulesh.decl.h lulesh.def.h
	$(CHARMC) $(CXXFLAGS) -c $<

# Generate Charm++ interface files
lulesh.decl.h lulesh.def.h: $(INTERFACE)
	$(CHARMC) $<

# Clean build files
clean:
	rm -f $(TARGET) $(OBJECTS) lulesh.decl.h lulesh.def.h charmrun

# Install target (copy to a standard location)
install: $(TARGET)
	cp $(TARGET) /usr/local/bin/

# Test target
test: $(TARGET)
	./charmrun +p4 ./$(TARGET) -s 10 -i 10

# Debug build
debug: CXXFLAGS += -g -DDEBUG
debug: LDFLAGS += -g
debug: $(TARGET)

# Performance build  
perf: CXXFLAGS += -O3 -DNDEBUG -ffast-math
perf: $(TARGET)

# Help target
help:
	@echo "Available targets:"
	@echo "  all     - Build the executable (default)"
	@echo "  clean   - Remove build files"
	@echo "  debug   - Build with debug flags"
	@echo "  perf    - Build with performance optimizations"
	@echo "  test    - Run a small test case"
	@echo "  install - Install to /usr/local/bin"
	@echo "  help    - Show this help message"
	@echo ""
	@echo "Usage examples:"
	@echo "  make"
	@echo "  make clean && make debug"
	@echo "  make test"
	@echo ""
	@echo "Running the program:"
	@echo "  ./charmrun +p<num_pes> ./lulesh [options]"
	@echo ""
	@echo "Options:"
	@echo "  -s <size>       : problem size (default: 30)"
	@echo "  -i <iterations> : number of iterations (default: large)"
	@echo "  -r <regions>    : number of regions (default: 11)"
	@echo "  -b <balance>    : load balance factor (default: 1)"
	@echo "  -c <cost>       : cost factor (default: 1)"
	@echo "  -p              : show progress"
	@echo "  -q              : quiet mode"
	@echo "  -h              : help"

.PHONY: all clean install test debug perf help
