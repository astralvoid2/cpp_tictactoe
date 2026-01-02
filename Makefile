CXX := g++
SRCDIR := src
BUILDDIR := build
TARGET := tictactoe

SRCS := $(wildcard $(SRCDIR)/*.cpp)
OBJS := $(SRCS:$(SRCDIR)/%.cpp=$(BUILDDIR)/%.o)

CXXFLAGS := -Wall -Wextra -MMD -MP
DEBUG_FLAGS := -g -O0 -DDEBUG
RELEASE_FLAGS := -O2 -DNDEBUG

ifeq ($(V),1)
    Q =
else
    Q = @
endif

.PHONY: all clean debug release rebuild help run

all: $(BUILDDIR)/$(TARGET)

debug: CXXFLAGS += $(DEBUG_FLAGS)
debug: all

release: CXXFLAGS += $(RELEASE_FLAGS)
release: all

$(BUILDDIR)/$(TARGET): $(OBJS)
	@mkdir -p $(BUILDDIR)
	$(Q)echo "Linking $@"
	$(Q)$(CXX) $(OBJS) -o $@

$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(BUILDDIR)
	$(Q)echo "Compiling $<"
	$(Q)$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	@echo "Cleaning build artifacts..."
	$(Q)rm -rf $(BUILDDIR)

rebuild: clean all

help:
	@echo "Available targets:"
	@echo "  all      - Build project (default)"
	@echo "  debug    - Build with debug symbols (-g -O0)"
	@echo "  release  - Build with optimization (-O2)"
	@echo "  clean    - Remove build artifacts"
	@echo "  rebuild  - Clean and rebuild"
	@echo "  run      - Build and execute"
	@echo "  help     - Show this help message"
	@echo ""
	@echo "Usage examples:"
	@echo "  make              # Build project"
	@echo "  make debug        # Build with debug info"
	@echo "  make release      # Build optimized version"
	@echo "  make clean        # Clean build directory"
	@echo "  make rebuild      # Clean and rebuild"
	@echo "  make run          # Build and run"
	@echo "  make V=1         # Verbose build"

run: all
	@echo "Running $(TARGET)..."
	$(Q)./$(BUILDDIR)/$(TARGET)

-include $(OBJS:.o=.d)
