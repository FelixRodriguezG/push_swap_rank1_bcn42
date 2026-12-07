# ==============================================================================
# 1. PROJECT
# ==============================================================================

NAME			= libft.a
PROJECT			= LIBFT
BUILD_DONE		= 0

# ==============================================================================
# 2. COMPILER AND FLAGS
# ==============================================================================

SHELL			:= /bin/bash
CC				= cc
AR				= ar -rcs
RM				= rm -f
MKDIR			= mkdir -p

MAKEFLAGS		+= --no-print-directory

CFLAGS			= -Wall -Wextra -Werror -I.

# ==============================================================================
# 3. DIRECTORIES AND HEADERS
# ==============================================================================

OBJ_DIR			= objs
HEADERS			= libft.h get_next_line.h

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

# Character manipulation

SRC_CHARS		= ft_isalnum.c \
				  ft_isalpha.c \
				  ft_isascii.c \
				  ft_isdigit.c \
				  ft_isprint.c \
				  ft_tolower.c \
				  ft_toupper.c

# Memory management

SRC_MEM			= ft_bzero.c \
				  ft_calloc.c \
				  ft_memchr.c \
				  ft_memcmp.c \
				  ft_memcpy.c \
				  ft_memmove.c \
				  ft_memset.c

# String manipulation

SRC_STR			= ft_atoi.c \
				  ft_strchr.c \
				  ft_strdup.c \
				  ft_strlcat.c \
				  ft_strlcpy.c \
				  ft_strlen.c \
				  ft_strncmp.c \
				  ft_strnstr.c \
				  ft_strrchr.c

# Additional functions

SRC_ADD			= ft_itoa.c \
				  ft_split.c \
				  ft_strjoin.c \
				  ft_strtrim.c \
				  ft_substr.c \
				  ft_strmapi.c \
				  ft_striteri.c

# File descriptor output

SRC_FD			= ft_putchar_fd.c \
				  ft_putstr_fd.c \
				  ft_putnbr_fd.c \
				  ft_putendl_fd.c

# Linked lists

SRC_LSTS		= ft_lstnew.c \
				  ft_lstadd_front.c \
				  ft_lstsize.c \
				  ft_lstlast.c \
				  ft_lstadd_back.c \
				  ft_lstdelone.c \
				  ft_lstclear.c \
				  ft_lstiter.c \
				  ft_lstmap.c
				  

SRC_GNL			= get_next_line.c \
				  get_next_line_utils.c 
# All sources

SRC_FILES		= $(SRC_CHARS) \
				  $(SRC_MEM) \
				  $(SRC_STR) \
				  $(SRC_ADD) \
				  $(SRC_FD) \
				  $(SRC_LSTS) \
				  $(SRC_GNL)

# Objects

OBJS			= $(SRC_FILES:%.c=$(OBJ_DIR)/%.o)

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

$(NAME): $(OBJS)
	@$(AR) $@ $^
	@printf "\n$(GREEN)✔ $(PROJECT)$(DEF_COLOR) - Build successful\n"
	$(eval BUILD_DONE = 1)

# ==============================================================================
# 8. COMPILATION
# ==============================================================================

$(OBJ_DIR)/%.o: %.c $(HEADES)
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
	@printf "$(RED)✕ $(PROJECT)$(DEF_COLOR) - Objects removed\n"

fclean:
	@$(RM) -r $(OBJ_DIR)
	@$(RM) $(NAME)
	@printf "$(RED)✕ $(PROJECT)$(DEF_COLOR) - Objects & library removed\n"

re: fclean
	@$(MAKE) all

# ==============================================================================
# 10. PHONY TARGETS
# ==============================================================================

.PHONY: all clean fclean re
