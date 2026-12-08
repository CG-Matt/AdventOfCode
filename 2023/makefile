.PHONY: all clean

SRC_DIR		= src
COM_DIR		= $(SRC_DIR)/common
SOL_DIR		= $(SRC_DIR)/solutions
BLD_DIR		= build
OUT_DIR		= $(BLD_DIR)/bin
COUT_DIR	= $(BLD_DIR)/common

COMMON		= $(wildcard $(COM_DIR)/*.cpp)
SOLS		= $(wildcard $(SOL_DIR)/*.cpp)

COM_OBJ		= $(patsubst $(COM_DIR)/%.cpp,$(COUT_DIR)/%.o,$(COMMON))
ALL_SOL		= $(patsubst $(SOL_DIR)/%.cpp,$(OUT_DIR)/%,$(SOLS))

CXX			= g++
CXXFLAGS	= -std=c++17 -Wall -Wextra
CPPFLAGS	= -I $(COM_DIR)
LDFLAGS		= -s
DEPFLAGS	= -MMD -MP -MF $@.d -MT $@

all: $(ALL_SOL)

-include $(addsuffix .d,$(COM_OBJ) $(ALL_SOL))

$(OUT_DIR)/%: $(SOL_DIR)/%.cpp $(COM_OBJ) | $(OUT_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(DEPFLAGS) $(LDFLAGS) -o $@ $< $(COM_OBJ)

$(COUT_DIR)/%.o: $(COM_DIR)/%.cpp | $(COUT_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(DEPFLAGS) -c -o $@ $<

$(OUT_DIR): | $(BLD_DIR)
	mkdir -p $@

$(COUT_DIR): | $(BLD_DIR)
	mkdir -p $@

$(BLD_DIR):
	mkdir -p $@

clean:
	$(RM) -r -- $(BLD_DIR)
