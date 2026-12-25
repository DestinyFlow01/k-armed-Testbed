#The only one that can be specified from command line argument :
# Default to Section3.c 
FILENAME_TARGET ?= Section3

#Default to not outputting
DEBUG ?= 0
OUTPUT_ASM ?= 0











# Basic setup
override CC := gcc
override CCFLAGS_COMPILE = 
override CCFLAGS_LINK := 
override SANITIZE_FLAG := -fsanitize=address,undefined -fno-omit-frame-pointer
override CCFLAGS_COMPILE_DEBUG := -g $(SANITIZE_FLAG) -O0 -DDEBUG
override CCFLAGS_LINK_DEBUG := $(SANITIZE_FLAG)
override CCFLAGS_LINK_LIB := -lm
override MODE =  $(if $(filter 0,$(DEBUG)),release,debug)
override LIB_DIR := Libraries
override OBJ_DIR_PARENT := build
override OBJ_DIR := $(OBJ_DIR_PARENT)/$(MODE)
override ASM_DIR_PARENT := assembler
override ASM_DIR := $(ASM_DIR_PARENT)/$(MODE)
override OUTPUT_DIR := Outputs
override TARGET := $(addsuffix _$(MODE).exe, $(FILENAME_TARGET))
override FILENAME_C_TARGET := $(addsuffix .c, $(FILENAME_TARGET))

ifneq ($(DEBUG),0)
	override CCFLAGS_COMPILE += $(CCFLAGS_COMPILE_DEBUG)
	override CCFLAGS_LINK += $(CCFLAGS_LINK_DEBUG)
else 
	override CCFLAGS_COMPILE += -O2
endif

# Files : Headers, C files and object files
override LIB_FILENAME_C := Learning.c
override LIB_FILENAME_HEADER := Bandit.h Learning.h Setup.h
override PATH_C := $(FILENAME_C_TARGET) $(addprefix $(LIB_DIR)/,$(LIB_FILENAME_C))
override PATH_HEADER := $(addprefix $(LIB_DIR)/,$(LIB_FILENAME_HEADER))
override PATH_OBJ := $(addprefix $(OBJ_DIR)/,$(FILENAME_C_TARGET:%.c=%.o)) $(addprefix $(OBJ_DIR)/,$(LIB_FILENAME_C:%.c=%.o))
VPATH := Libraries




# Special : generating assembly files 
override PATH_ASM := $(addprefix $(ASM_DIR)/,$(FILENAME_C_TARGET:%.c=%.s)) $(addprefix $(ASM_DIR)/,$(LIB_FILENAME_C:%.c=%.s))


# PERF tools : 
override PERF := perf
override PERF_STAT_FLAGS := stat -d
override PERF_RECORD_FLAGS := record -g
override TEXT := perf.txt






.PHONY: clean dirclean fileclean status move \
		run assembly profile perf-stat perf-record

# Basic building commands : 
run : $(TARGET) 
	@printf "Running %s\n\n" $(TARGET)
	./$(TARGET)
ifneq ($(OUTPUT_ASM), 0)
	@printf "\nDetected additional request for assembly : \n"
	@$(MAKE) assembly
endif
	@printf "\n\nCurrent file state : \n"
	@ls
	$(MAKE) move

$(TARGET) : $(PATH_OBJ)
	$(CC) $(CCFLAGS_LINK) $(PATH_OBJ) -o $(TARGET) $(CCFLAGS_LINK_LIB)

$(OBJ_DIR) : 
	mkdir -p $(OBJ_DIR)
	@printf "%s has been made\n\n" $(OBJ_DIR)

$(PATH_OBJ) : $(OBJ_DIR)/%.o : %.c | $(OBJ_DIR) 
	$(CC) $(CCFLAGS_COMPILE) -MMD -MP -c $< -o $@  
-include $(PATH_OBJ:.o=.d)


# Making assembly files
assembly : $(PATH_C) $(PATH_HEADER) $(PATH_ASM)

$(PATH_ASM) : $(ASM_DIR)/%.s : %.c | $(ASM_DIR) 
	$(CC) $(CCFLAGS_COMPILE) -MMD -MP -S $< -o $@  
-include $(PATH_ASM:.s=.d)

$(ASM_DIR) : 
	mkdir -p $(ASM_DIR)


# Performance measurement : 
profile :
	$(MAKE) DEBUG=0 perf-stat
	$(MAKE) DEBUG=0 perf-record

perf-stat : $(OBJ_DIR) $(TARGET)
	$(PERF) $(PERF_STAT_FLAGS) -o $(TEXT) ./$(TARGET)

perf-record : $(OBJ_DIR) $(TARGET)
	$(PERF) $(PERF_RECORD_FLAGS) ./$(TARGET)
	$(PERF) report


# Cleaning, moving and printing status : 
status : 
	@printf "\n\nCurrent file state : \n"
	@ls

fileclean : 
	rm -f *.exe

clean : 
	$(MAKE) dirclean
	$(MAKE) fileclean
	rm -f perf.* *.csv
	$(MAKE) status

dirclean : 
	rm -rf $(OBJ_DIR_PARENT) $(ASM_DIR_PARENT)

$(OUTPUT_DIR)/$(FILENAME_TARGET) : 
	mkdir -p "$(OUTPUT_DIR)/$(FILENAME_TARGET)"

move : $(OUTPUT_DIR)/$(FILENAME_TARGET)
	mv -fv *.csv "$(OUTPUT_DIR)/$(FILENAME_TARGET)/"