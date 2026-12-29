# Compiler and Flags
CXX      := g++
STD      := -std=c++20
WARN     := -Wall -Wextra -Wshadow -Wconversion -Wfloat-equal
INC      := -isystem include
DEPFLAGS := -MMD -MP

# Build Mode Flags (Default: Release)
OPT      := -O2
DBG      := -g3 -DDEBUG -fsanitize=address,undefined

CXXFLAGS := $(STD) $(WARN) $(INC) $(DEPFLAGS) $(OPT)
LDFLAGS  := -static

# Judge Settings (Time Limit in milliseconds)
TL       := 2000

# Directories & Files
BIN_DIR   := bin
BUILD_DIR := build
SRC_DIR   := src
TOOLS_DIR := tools
FILE_DIR  := files

TARGET     := $(BIN_DIR)/main.exe
TARGET_WIN := .\$(BIN_DIR)\main.exe
GEN_SRC    := $(TOOLS_DIR)/gen.cpp
GEN_EXE    := $(BIN_DIR)/gen.exe
GEN_WIN    := .\$(BIN_DIR)\gen.exe

INPUT      := $(FILE_DIR)\input.in
OUTPUT     := $(FILE_DIR)\output.out
EXPECTED   := $(FILE_DIR)\expected.out

# ANSI Colors (VS Code Dark+ Terminal Palette)
ESC    := $(shell powershell -NoProfile -Command "[char]27")
BOLD   := $(ESC)[1m
DIM    := $(ESC)[90m
BLUE   := $(ESC)[94m
GREEN  := $(ESC)[92m
YELLOW := $(ESC)[93m
RED    := $(ESC)[91m
RESET  := $(ESC)[0m

# Source, Object, and Dependency Discovery
SRCS := $(wildcard *.cpp) $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

-include $(DEPS)

.PHONY: all debug run gen grun test diff console clean help

# Default Rule
all: $(TARGET)

# Debug Build
debug: CXXFLAGS := $(STD) $(WARN) $(INC) $(DEPFLAGS) $(DBG)
debug: LDFLAGS  := -fsanitize=address,undefined
debug: clean $(TARGET)

# Link Main Executable
$(TARGET): $(OBJS)
	@if not exist "$(BIN_DIR)" mkdir "$(BIN_DIR)"
	@echo $(DIM) *  Linking target: $@ $(RESET)
	@$(CXX) $(LDFLAGS) -o "$@" $^
	@echo $(GREEN) *  Build finished successfully. $(RESET)

# Compile Source Files from src/ into build/src/
$(BUILD_DIR)/$(SRC_DIR)/%.o: $(SRC_DIR)/%.cpp
	@if not exist "$(BUILD_DIR)\$(SRC_DIR)" mkdir "$(BUILD_DIR)\$(SRC_DIR)"
	@echo $(DIM) *  Compiling: $< $(RESET)
	@$(CXX) $(CXXFLAGS) -c "$<" -o "$@"

# Compile Source Files from root into build/
$(BUILD_DIR)/%.o: %.cpp
	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
	@echo $(DIM) *  Compiling: $< $(RESET)
	@$(CXX) $(CXXFLAGS) -c "$<" -o "$@"

# Build Random Input Generator (auto-detects testgen.h or testgen.hpp)
$(GEN_EXE): $(GEN_SRC) $(wildcard include/testgen.*)
	@if not exist "$(BIN_DIR)" mkdir "$(BIN_DIR)"
	@echo $(DIM) *  Compiling generator: $< $(RESET)
	@$(CXX) $(CXXFLAGS) $(LDFLAGS) $< -o "$@"

# Generate Random Input into files/input.in
gen: $(GEN_EXE)
	@if not exist "$(FILE_DIR)" mkdir "$(FILE_DIR)"
	@$(GEN_WIN)
	@echo.
	@echo $(BLUE)[Generated Input]$(RESET) $(INPUT)
	@type "$(INPUT)"
	@echo.

# Generate Random Input AND Solve with main.cpp
grun: gen run

# Execute Directly & Display files/output.out
run: all
	@if not exist "$(FILE_DIR)" mkdir "$(FILE_DIR)"
	@if not exist "$(INPUT)" type nul > "$(INPUT)"
	@type nul > "$(OUTPUT)"
	@echo.
	@echo $(BLUE)[Running]$(RESET) $(TARGET_WIN) $(DIM)(files\input.in -^> files\output.out)$(RESET)
	@powershell -NoProfile -Command "\
		$$sw = [System.Diagnostics.Stopwatch]::StartNew(); \
		& '$(TARGET_WIN)'; \
		$$code = $$LASTEXITCODE; \
		$$sw.Stop(); \
		$$ms = [math]::Round($$sw.Elapsed.TotalMilliseconds, 2); \
		if ((Test-Path '$(OUTPUT)') -and ((Get-Item '$(OUTPUT)').Length -gt 0)) { \
			Get-Content '$(OUTPUT)'; \
		} else { \
			Write-Host '$(DIM)(no output in files\output.out)$(RESET)'; \
		} \
		Write-Host ''; \
		if ($$code -eq 0) { \
			Write-Host ('$(BLUE)[Done]$(RESET) exited with code=' + $$code + ' in ' + $$ms + ' ms'); \
		} else { \
			Write-Host ('$(RED)[Done]$(RESET) exited with code=' + $$code + ' in ' + $$ms + ' ms'); \
			exit $$code; \
		}"

# Competitive Programming Judge & Line-by-Line Output Comparator
test: all
	@if not exist "$(FILE_DIR)" mkdir "$(FILE_DIR)"
	@if not exist "$(INPUT)" type nul > "$(INPUT)"
	@if not exist "$(EXPECTED)" type nul > "$(EXPECTED)"
	@type nul > "$(OUTPUT)"
	@echo.
	@echo $(BLUE)[Judge]$(RESET) Testing $(TARGET_WIN) $(DIM)(TL: $(TL) ms)$(RESET)
	@powershell -NoProfile -Command "\
		$$sw = [System.Diagnostics.Stopwatch]::StartNew(); \
		$$proc = Start-Process -FilePath (Resolve-Path '$(TARGET_WIN)') -WorkingDirectory (Get-Location) -NoNewWindow -PassThru; \
		$$finished = $$proc.WaitForExit($(TL)); \
		$$sw.Stop(); \
		$$ms = [math]::Round($$sw.Elapsed.TotalMilliseconds, 2); \
		if (-not $$finished) { \
			try { $$proc.Kill() } catch {}; \
			Write-Host '$(BOLD)$(YELLOW)[VERDICT] TLE - Time Limit Exceeded$(RESET) (> $(TL) ms)'; \
			exit 1; \
		} \
		if ($$proc.ExitCode -ne 0) { \
			Write-Host ('$(BOLD)$(RED)[VERDICT] RE - Runtime Error$(RESET) (exit code ' + $$proc.ExitCode + ', ' + $$ms + ' ms)'); \
			exit 1; \
		} \
		if ((Get-Item '$(EXPECTED)').Length -eq 0) { \
			Write-Host '$(YELLOW)[WARN] files\expected.out is empty. Paste expected output there to grade.$(RESET)'; \
			exit 0; \
		} \
		$$out = @(Get-Content '$(OUTPUT)' | ForEach-Object { $$_.TrimEnd() }); \
		while ($$out.Count -gt 0 -and $$out[-1] -eq '') { $$out = if ($$out.Count -gt 1) { $$out[0..($$out.Count-2)] } else { @() } } \
		$$exp = @(Get-Content '$(EXPECTED)' | ForEach-Object { $$_.TrimEnd() }); \
		while ($$exp.Count -gt 0 -and $$exp[-1] -eq '') { $$exp = if ($$exp.Count -gt 1) { $$exp[0..($$exp.Count-2)] } else { @() } } \
		$$max = [Math]::Max($$out.Count, $$exp.Count); \
		$$mismatch = -1; \
		for ($$i = 0; $$i -lt $$max; $$i++) { \
			$$o = if ($$i -lt $$out.Count) { $$out[$$i] } else { '<EOF>' }; \
			$$e = if ($$i -lt $$exp.Count) { $$exp[$$i] } else { '<EOF>' }; \
			if ($$o -cne $$e) { if ($$mismatch -eq -1) { $$mismatch = $$i } } \
		} \
		if ($$mismatch -eq -1) { \
			Write-Host ('$(BOLD)$(GREEN)[VERDICT] AC - Accepted$(RESET) (' + $$ms + ' ms)'); \
		} else { \
			Write-Host ('$(BOLD)$(RED)[VERDICT] WA - Wrong Answer$(RESET) on line ' + ($$mismatch + 1) + ' (' + $$ms + ' ms)'); \
			Write-Host '$(DIM)  ----------------------------------------------------------------$(RESET)'; \
			Write-Host ('$(BOLD)  {0,-6} | {1,-26} | {2,-26}$(RESET)' -f 'Line', 'Expected (expected.out)', 'Received (output.out)'); \
			Write-Host '$(DIM)  -------+----------------------------+----------------------------$(RESET)'; \
			for ($$i = 0; $$i -lt $$max; $$i++) { \
				$$o = if ($$i -lt $$out.Count) { $$out[$$i] } else { '<EOF>' }; \
				$$e = if ($$i -lt $$exp.Count) { $$exp[$$i] } else { '<EOF>' }; \
				if ($$o -ceq $$e) { \
					Write-Host ('$(DIM)  {0,-6} | {1,-26} | {2,-26}  [OK]$(RESET)' -f ($$i + 1), $$e, $$o); \
				} else { \
					Write-Host ('$(RED)  {0,-6} | {1,-26} | {2,-26}  <-- DIFF$(RESET)' -f ($$i + 1), $$e, $$o); \
				} \
			} \
			Write-Host '$(DIM)  ----------------------------------------------------------------$(RESET)'; \
		}"

# Always Show Side-by-Side Diff Table (Even on AC)
diff:
	@if not exist "$(OUTPUT)" type nul > "$(OUTPUT)"
	@if not exist "$(EXPECTED)" type nul > "$(EXPECTED)"
	@powershell -NoProfile -Command "\
		$$out = @(Get-Content '$(OUTPUT)' | ForEach-Object { $$_.TrimEnd() }); \
		$$exp = @(Get-Content '$(EXPECTED)' | ForEach-Object { $$_.TrimEnd() }); \
		$$max = [Math]::Max($$out.Count, $$exp.Count); \
		if ($$max -eq 0) { \
			Write-Host '$(YELLOW)  [INFO] Both expected.out and output.out are empty.$(RESET)'; \
			exit 0; \
		} \
		Write-Host '$(DIM)  ----------------------------------------------------------------$(RESET)'; \
		Write-Host ('$(BOLD)  {0,-6} | {1,-26} | {2,-26}$(RESET)' -f 'Line', 'Expected (expected.out)', 'Received (output.out)'); \
		Write-Host '$(DIM)  -------+----------------------------+----------------------------$(RESET)'; \
		for ($$i = 0; $$i -lt $$max; $$i++) { \
			$$o = if ($$i -lt $$out.Count) { $$out[$$i] } else { '<EOF>' }; \
			$$e = if ($$i -lt $$exp.Count) { $$exp[$$i] } else { '<EOF>' }; \
			if ($$o -ceq $$e) { \
				Write-Host ('$(GREEN)  {0,-6} | {1,-26} | {2,-26}  [OK]$(RESET)' -f ($$i + 1), $$e, $$o); \
			} else { \
				Write-Host ('$(RED)  {0,-6} | {1,-26} | {2,-26}  <-- DIFF$(RESET)' -f ($$i + 1), $$e, $$o); \
			} \
		} \
		Write-Host '$(DIM)  ----------------------------------------------------------------$(RESET)';"

# Execute Interactively in Console
console: all
	@echo.
	@echo $(BLUE)[Running]$(RESET) $(TARGET_WIN)
	@$(TARGET_WIN)
	@echo.
	@echo $(BLUE)[Done]$(RESET) interactive session ended

# Clean Build Artifacts
clean:
	@echo $(DIM) *  Cleaning build artifacts... $(RESET)
	@if exist "$(BUILD_DIR)" rmdir /S /Q "$(BUILD_DIR)"
	@if exist "$(BIN_DIR)" rmdir /S /Q "$(BIN_DIR)"

# Display Available Commands
help:
	@echo $(BOLD)Competitive Programming Judge & Build Tasks:$(RESET)
	@echo   $(BLUE)make$(RESET)              Build release binary
	@echo   $(BLUE)make debug$(RESET)        Build with debug symbols and sanitizers
	@echo   $(BLUE)make gen$(RESET)          Generate random input into files\input.in
	@echo   $(BLUE)make grun$(RESET)         Generate random input AND solve it with main.cpp
	@echo   $(BLUE)make run$(RESET)          Run binary on current files\input.in
	@echo   $(BLUE)make test$(RESET)         Grade files\output.out vs files\expected.out (AC/WA/TLE/RE)
	@echo   $(BLUE)make diff$(RESET)         Compare files\output.out and files\expected.out side-by-side
	@echo   $(BLUE)make clean$(RESET)        Remove build/ and bin/ directories

