NAME        := libftprintf.a
CC          := cc
CFLAGS      := -Wall -Wextra -Werror
AR          := ar rcs
RM          := rm -f

LIBFT_DIR   := libft
LIBFT       := $(LIBFT_DIR)/libft.a

MANDATORY_DIR := mandatory
BONUS_DIR     := bonus
BUILD_DIR     := build

INC_MANDATORY := $(MANDATORY_DIR)
INC_BONUS     := $(BONUS_DIR) $(LIBFT_DIR)


MANDATORY_SRCS := \
	ft_printf.c \
	print_funcs.c

BONUS_SRCS := \
	ft_printf_bonus.c \
	placeholder_bonus.c \
	print_char_bonus.c \
	print_decimal_int_bonus.c \
	print_decimal_uint_bonus.c \
	print_hexadecimal_int_bonus.c \
	print_pointer_bonus.c \
	print_str_bonus.c \
	utils_bonus.c

MANDATORY_SRCS := $(addprefix $(MANDATORY_DIR)/,$(MANDATORY_SRCS))
BONUS_SRCS     := $(addprefix $(BONUS_DIR)/,$(BONUS_SRCS))

MANDATORY_OBJS := $(addprefix $(BUILD_DIR)/,$(notdir $(MANDATORY_SRCS:.c=.o)))
BONUS_OBJS     := $(addprefix $(BUILD_DIR)/,$(notdir $(BONUS_SRCS:.c=.o)))

all: $(NAME)

bonus: $(LIBFT) bonus_build

bonus_build: $(BONUS_OBJS)
	cp $(LIBFT) $(NAME)
	$(AR) $(NAME) $(BONUS_OBJS)

$(NAME): $(MANDATORY_OBJS)
	$(AR) $(NAME) $(MANDATORY_OBJS)

# Mandatório
$(BUILD_DIR)/%.o: $(MANDATORY_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(addprefix -I,$(INC_MANDATORY)) $(CFLAGS) -c $< -o $@

# Bônus
$(BUILD_DIR)/%.o: $(BONUS_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(addprefix -I,$(INC_BONUS)) $(CFLAGS) -c $< -o $@

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR) bonus

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	$(RM) $(MANDATORY_OBJS) $(BONUS_OBJS)

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	$(RM) $(NAME)

re: fclean all

.PHONY: all bonus clean fclean re
