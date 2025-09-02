NAME = libasm.a

SRCS = ft_strlen.s \
       ft_strcpy.s \
       ft_strcmp.s \
       ft_write.s \
       ft_read.s \
       ft_strdup.s

OBJS = $(SRCS:.s=.o)

NASM = nasm
NASMFLAGS = -f elf64

AR = ar rcs
RM = rm -f

# Colors
RED = \033[0;31m
GREEN = \033[0;32m
YELLOW = \033[1;33m
BLUE = \033[0;34m
PURPLE = \033[0;35m
CYAN = \033[0;36m
WHITE = \033[1;37m
RESET = \033[0m

all: header $(NAME) footer

header:
	@echo "$(CYAN)"
	@echo "  ██╗     ██╗██████╗  █████╗ ███████╗███╗   ███╗"
	@echo "  ██║     ██║██╔══██╗██╔══██╗██╔════╝████╗ ████║"
	@echo "  ██║     ██║██████╔╝███████║███████╗██╔████╔██║"
	@echo "  ██║     ██║██╔══██╗██╔══██║╚════██║██║╚██╔╝██║"
	@echo "  ███████╗██║██████╔╝██║  ██║███████║██║ ╚═╝ ██║"
	@echo "  ╚══════╝╚═╝╚═════╝ ╚═╝  ╚═╝╚══════╝╚═╝     ╚═╝"
	@echo "$(RESET)"
	@echo "$(WHITE)  Assembly Library - Getting familiar with ASM$(RESET)"
	@echo "$(YELLOW)  Compiling...$(RESET)\n"

footer:
	@echo "\n$(GREEN)  ✓ $(NAME) successfully created!$(RESET)"
	@echo "$(BLUE)  Ready for testing and submission$(RESET)\n"

$(NAME): $(OBJS)
	@$(AR) $(NAME) $(OBJS)

%.o: %.s
	@echo "$(PURPLE)  [ASM]$(RESET) $< $(YELLOW)→$(RESET) $@"
	@$(NASM) $(NASMFLAGS) $< -o $@

clean:
	@echo "$(RED)  Cleaning object files...$(RESET)"
	@$(RM) $(OBJS) test

fclean: clean
	@echo "$(RED)  Cleaning $(NAME)...$(RESET)"
	@$(RM) $(NAME)

re: fclean all

test: $(NAME) main.c
	@echo "$(YELLOW)  Building test executable...$(RESET)"
	@gcc -Wall -Wextra -Werror main.c -L. -lasm -o test
	@echo "$(GREEN)  Test ready! Run ./test$(RESET)"

.PHONY: all clean fclean re test header footer