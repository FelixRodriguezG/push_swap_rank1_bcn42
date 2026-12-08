# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: felix <felix@student.42.fr>                +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/11/17 21:28:12 by imelkonj          #+#    #+#              #
#    Updated: 2026/12/07 12:51:05 by felix            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# ==============================================================================
# 1. PROGRAM
# ==============================================================================

NAME			= push_swap
BONUS_NAME		= checker
PROJECT			= PUSH_SWAP
BUILD_DONE		= 0

# ==============================================================================
# 2. COMPILER AND FLAGS
# ==============================================================================

SHELL			:= /bin/bash
CC				= cc
RM				= rm -f
MKDIR			= mkdir -p

MAKEFLAGS		+= --no-print-directory

CFLAGS			= -Wall -Wextra -Werror -I$(INCLUDES) -I$(LIBFT_DIR)
DEBUG_FLAGS		= -g3 -O0

# ==============================================================================
# 3. DIRECTORIES AND LIBRARIES
# ==============================================================================

SRC_DIR			= srcs
CHECKER_DIR		= checker
OBJ_DIR			= objs
INCLUDES		= includes
LIBFT_DIR		= libft

LIBFT			= $(LIBFT_DIR)/libft.a
HEADERS		= $(INCLUDES)/push_swap.h \
			  $(LIBFT_DIR)/libft.h

# ==============================================================================
# 4. COLORS
# ==============================================================================

DEF_COLOR		= \033[0m
GRAY			= \033[38;2;128;128;128m
RED				= \033[38;2;255;85;85m
GREEN			= \033[38;2;80;250;123m
YELLOW			= \033[38;2;255;215;0m
BLUE			= \033[38;2;97;175;239m
MAGENTA			= \033[38;2;189;147;249m
CYAN			= \033[38;2;139;233;253m
WHITE			= \033[38;2;255;255;255m

# ==============================================================================
# 5. SOURCE FILES
# ==============================================================================

# Entry points

MAIN			= $(SRC_DIR)/main.c
CHECKER_MAIN 		= $(SRC_DIR)/$(CHECKER_DIR)/checker.c

# Parsing

PARSING			= $(addprefix $(SRC_DIR)/parsing/, \
				  parse_options.c \
				  parse_numbers.c \
				  parse_int.c)

# Stack management

STACK			= $(addprefix $(SRC_DIR)/stack/, \
				  stack_create.c \
				  stack_remove.c \
				  stack_query.c \
				  stack_order.c \
				  stack_metrics.c)

# Operations

MOVEMENTS		= $(addprefix $(SRC_DIR)/operations/, \
				  swap_movements.c \
				  push_movements.c \
				  rotate_movements.c \
				  reverse_rotate_movements.c \
				  move_to_top.c)

# Sorting strategies

STRATEGIES		= $(addprefix $(SRC_DIR)/strategies/, \
				  execute_strategy.c \
				  adaptive/adaptive.c \
				  small_sort/small_sort.c \
				  simple/simple.c \
				  simple/simple_cost.c \
				  medium/medium.c \
				  medium/medium_chunks.c \
				  complex/complex.c \
				  complex/complex_partition.c)

# Benchmark

BENCHMARK		= $(addprefix $(SRC_DIR)/bench/, \
				  bench.c \
				  bench_operations.c)

# Error handling

ERROR			= $(SRC_DIR)/error/error.c

# Mandatory sources

SRCS_MANDATORY	= $(MAIN) \
				  $(PARSING) \
				  $(STACK) \
				  $(MOVEMENTS) \
				  $(STRATEGIES) \
				  $(BENCHMARK) \
				  $(ERROR)

# Objects

OBJS			= $(SRCS_MANDATORY:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

CHECKER_OBJ 		= $(OBJ_DIR)/checker/checker.o

# ==============================================================================
# 6. PROGRESS BAR
# ==============================================================================

TOTAL			= $(words $(OBJS))
BAR_WIDTH		= 30

# ==============================================================================
# 7. BUILD RULES
# ==============================================================================

all: $(NAME)
	@if [ "$(BUILD_DONE)" = "0" ]; then \
		printf "$(CYAN)● $(PROJECT)$(DEF_COLOR) - Already up to date\n"; \
	fi

$(NAME): $(LIBFT) $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)
	@printf "\n$(GREEN)✔ $(PROJECT)$(DEF_COLOR) - Build successful\n"
	$(eval BUILD_DONE = 1)

# Always enter Libft's Makefile so it can decide whether it needs rebuilding.
$(LIBFT): FORCE
	@$(MAKE) -C $(LIBFT_DIR)

# Phony target used to force Make to re-check Libft on every build.
FORCE:

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(LIBFT) $(OBJS) $(CHECKER_OBJ)
	@$(CC) $(CFLAGS) $(filter-out $(OBJ_DIR)/main.o,$(OBJS)) $(CHECKER_OBJ) $(LIBFT) -o $(BONUS_NAME)

$(CHECKER_OBJ): $(CHECKER_MAIN) $(HEADERS)
	@$(MKDIR) $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@

# ==============================================================================
# 8. COMPILATION
# ==============================================================================

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	@$(MKDIR) $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@
	@count=0; \
	for obj in $(OBJS); do \
		if [ -f "$$obj" ]; then \
			count=$$((count + 1)); \
		fi; \
	done; \
	filled=$$((count * $(BAR_WIDTH) / $(TOTAL))); \
	empty=$$(($(BAR_WIDTH) - filled)); \
	printf "\r\033[K$(CYAN)%-12s $(GREEN)[" "$(PROJECT)"; \
	printf "%*s" $$filled "" | tr ' ' '#'; \
	printf "$(GRAY)"; \
	printf "%*s" $$empty "" | tr ' ' '-'; \
	printf "$(GREEN)] %d/%d$(DEF_COLOR)" $$count $(TOTAL)

# ==============================================================================
# 9. CLEANING RULES
# ==============================================================================

clean:
	@$(RM) -r $(OBJ_DIR)
	@$(MAKE) clean -C $(LIBFT_DIR)
	@printf "$(RED)✕ $(PROJECT)$(DEF_COLOR) - Objects removed\n"

fclean:
	@$(RM) -r $(OBJ_DIR)
	@$(RM) $(NAME)
	@$(RM) $(NAME) $(BONUS_NAME)
	@$(MAKE) fclean -C $(LIBFT_DIR)
	@printf "$(RED)✕ $(PROJECT)$(DEF_COLOR) - Objects & binary removed\n"

re: fclean
	@$(MAKE) all

# ==============================================================================
# 10. DEBUGGING RULES
# ==============================================================================

debug:
	@$(MAKE) fclean
	@printf "$(YELLOW)[ DEBUG MODE ]$(DEF_COLOR)\n"
	@$(MAKE) all CFLAGS="$(CFLAGS) $(DEBUG_FLAGS)"

gdb: debug
	@gdb --args ./$(NAME) $(ARGS)

# ==============================================================================
# 11. PHONY TARGETS
# ==============================================================================

.PHONY: all clean fclean re debug gdb bonus FORCE
