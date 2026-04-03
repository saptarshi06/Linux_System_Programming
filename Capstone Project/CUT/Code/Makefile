# 1. Compiler and Flags
CXX      := g++
# Automatically find all subdirectories in src to add to the include path
INCLUDE_FLAGS := $(shell find src -type d | sed 's/^/-I/')
CXXFLAGS      := -g -Wall -Wextra $(INCLUDE_FLAGS)
LDFLAGS       := 

# 2. Directories
SRC_DIR := src
OBJ_DIR := obj
BIN_DIR := bin
REP_DIR := reports

# 3. Source Files
COMMON_SRCS := \
    $(SRC_DIR)/client/NodeAgent.cpp \
    $(SRC_DIR)/controller/CentralController.cpp \
    $(SRC_DIR)/engine/EnforcementEngine.cpp \
    $(SRC_DIR)/manager/PolicyManager.cpp \
    $(SRC_DIR)/registry/CentralRegistry.cpp \
    $(SRC_DIR)/server/ConcurrentServer.cpp \
    $(SRC_DIR)/utils/DiagnosticLogger.cpp \
    $(SRC_DIR)/utils/StringUtil.cpp

# 4. Main files
CONTROLLER_MAIN := $(SRC_DIR)/main_controller.cpp
NODE_MAIN       := $(SRC_DIR)/main_node.cpp

# 5. Object files
COMMON_OBJS     := $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(COMMON_SRCS))
CONTROLLER_OBJ  := $(OBJ_DIR)/main_controller.o
NODE_OBJ        := $(OBJ_DIR)/main_node.o

# 6. Final binaries
CONTROLLER_BIN := $(BIN_DIR)/controller_app
NODE_BIN       := $(BIN_DIR)/node_app

# 7. Default rule
all: $(CONTROLLER_BIN) $(NODE_BIN)

# 8. Link controller_app
$(CONTROLLER_BIN): $(COMMON_OBJS) $(CONTROLLER_OBJ) | $(BIN_DIR)
	$(CXX) $^ -o $@ $(LDFLAGS)
	@echo "Created binary: $@"

# 9. Link node_app
$(NODE_BIN): $(COMMON_OBJS) $(NODE_OBJ) | $(BIN_DIR)
	$(CXX) $^ -o $@ $(LDFLAGS)
	@echo "Created binary: $@"

# 10. Compile common sources
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@
	@echo "Compiled: $<"

# 11. Compile main files
$(OBJ_DIR)/main_controller.o: $(CONTROLLER_MAIN) | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@
	@echo "Compiled: $<"

$(OBJ_DIR)/main_node.o: $(NODE_MAIN) | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@
	@echo "Compiled: $<"

# 12. Directory creation
$(BIN_DIR) $(OBJ_DIR) $(REP_DIR):
	mkdir -p $@

# 13. Valgrind - Full Project Report
# This runs both and stores them in a dedicated folder
VG_FLAGS := --leak-check=full --show-leak-kinds=all --track-origins=yes

valgrind: all | $(REP_DIR)
	@echo "Running Valgrind on Controller..."
	-valgrind $(VG_FLAGS) --log-file=$(REP_DIR)/valgrind.log ./$(CONTROLLER_BIN)
	@echo "Running Valgrind on Node..."
	-valgrind $(VG_FLAGS) --log-file=$(REP_DIR)/node.log ./$(NODE_BIN)
	@echo "Valgrind reports generated in $(REP_DIR)/"

# 14. Clean
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR) $(REP_DIR)
	@echo "Cleaned all binaries, objects, and reports."

.PHONY: all clean valgrind
