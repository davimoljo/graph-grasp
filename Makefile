CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -O2 -Iinclude
LDFLAGS  :=

ifeq ($(OS),Windows_NT)
    EXE_EXT := .exe
    ifeq ($(findstring sh,$(SHELL)),)
        MKDIR = if not exist "$(subst /,\,$(1))" mkdir "$(subst /,\,$(1))"
        RMDIR = if exist "$(subst /,\,$(1))" rmdir /s /q "$(subst /,\,$(1))"
    else
        MKDIR = mkdir -p $(1)
        RMDIR = rm -rf $(1)
    endif
else
    EXE_EXT :=
    MKDIR = mkdir -p $(1)
    RMDIR = rm -rf $(1)
endif

SRC_DIR   := src
BUILD_DIR := build
BIN_DIR   := bin
TARGET    := $(BIN_DIR)/graph-grasp$(EXE_EXT)

SRCS := $(wildcard $(SRC_DIR)/*.cpp $(SRC_DIR)/*/*.cpp)
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

.PHONY: all debug clean rebuild help test

all: $(TARGET)

debug: CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -DDEBUG -Iinclude
debug: clean $(TARGET)

$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@$(call MKDIR,$(dir $@))
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BIN_DIR):
	$(call MKDIR,$(BIN_DIR))

$(BUILD_DIR):
	$(call MKDIR,$(BUILD_DIR))

clean:
	$(call RMDIR,$(BUILD_DIR))
	$(call RMDIR,$(BIN_DIR))

rebuild: clean all

# Testes: compila tests/*.cpp com os módulos do projeto (menos o main.cpp) e roda
test: $(filter-out $(BUILD_DIR)/main.o,$(OBJS)) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) tests/*.cpp $^ -o $(BIN_DIR)/testes$(EXE_EXT)
	./$(BIN_DIR)/testes$(EXE_EXT)

help:
	@echo "Alvos disponiveis:"
	@echo "  make          - Compila o projeto em modo release ($(TARGET))"
	@echo "  make debug    - Compila com simbolos de depuracao (-g)"
	@echo "  make clean    - Remove arquivos de build e binario"
	@echo "  make rebuild  - Limpa e recompila o projeto"
	@echo "  make test     - Compila e executa os testes de integracao"

-include $(DEPS)