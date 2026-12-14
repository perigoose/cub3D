NAME := cub3D

SRC_DIR := src
OBJ_DIR := obj
LIBFT_DIR := libft
LIBFT := $(LIBFT_DIR)/libft.a

# MiniLibX differs per OS: X11 static lib on Linux, Cocoa dylib on macOS
UNAME := $(shell uname)
ifeq ($(UNAME),Linux)
	MLX_DIR := minilibx-linux
	MLX := $(MLX_DIR)/libmlx.a
	MLX_LIBS := -lmlx -lXext -lX11 -lz
else ifeq ($(UNAME),Darwin)
	MLX_DIR := minilibx-macos
	MLX := $(MLX_DIR)/libmlx.dylib
	MLX_LIBS := -lmlx -lz -Wl,-rpath,@executable_path/$(MLX_DIR)
	MLX_POSTBUILD := install_name_tool -id @rpath/libmlx.dylib $(MLX)
else
	$(error Unsupported OS $(UNAME))
endif

CFLAGS := -Wall -Wextra -Werror -std=c99
CPPFLAGS := -Iinclude -I$(LIBFT_DIR)/include -I$(MLX_DIR) -MMD -MP -D_POSIX_C_SOURCE=200809L
LDFLAGS := -L$(LIBFT_DIR) -L$(MLX_DIR)
LDLIBS := -lft $(MLX_LIBS) -lm

ifeq ($(DEBUG),1)
	CFLAGS += -g3
endif

# Quiet by default, `make V=1` prints full commands
ifeq ($(V),1)
	Q :=
else
	Q := @
endif

SRCS := $(sort $(shell find $(SRC_DIR) -name '*.c'))
OBJS := $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:.o=.d)
LIBFT_FLAGS := -C $(LIBFT_DIR) --no-print-directory LOG_PREFIX=$(LIBFT_DIR)/

all: $(NAME)

$(NAME): $(LIBFT) $(MLX) $(OBJS)
	@printf '  %-6s %s\n' LD $@
	$(Q)$(CC) $(LDFLAGS) $(OBJS) $(LDLIBS) -o $@

# Fetch submodules before compiling: our sources include their headers
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(LIBFT_DIR)/Makefile $(MLX_DIR)/Makefile
	@mkdir -p $(dir $@)
	@printf '  %-6s %s\n' CC $<
	$(Q)$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(LIBFT): $(LIBFT_DIR)/Makefile
	$(Q)$(MAKE) $(LIBFT_FLAGS)

# Fetch submodules if missing
$(LIBFT_DIR)/Makefile $(MLX_DIR)/Makefile:
	@printf '  %-6s %s\n' GIT $(@D)
	$(Q)git submodule update --init --quiet $(@D)

# MiniLibX is noisy: build it quietly, rerun verbosely only if it fails
$(MLX): $(MLX_DIR)/Makefile
	@printf '  %-6s %s\n' MAKE $(MLX_DIR)
	$(Q)$(MAKE) -C $(MLX_DIR) >/dev/null 2>&1 || $(MAKE) -C $(MLX_DIR)
	$(Q)$(MLX_POSTBUILD)

clean:
	@printf '  %-6s %s\n' RM '$(OBJ_DIR) $(NAME)'
	$(Q)$(RM) -r $(OBJ_DIR) $(NAME)
	$(if $(wildcard $(LIBFT_DIR)/Makefile),$(Q)$(MAKE) $(LIBFT_FLAGS) clean)
	$(if $(wildcard $(MLX_DIR)/Makefile),$(Q)$(MAKE) -C $(MLX_DIR) --silent clean)

-include $(DEPS)

.PHONY: all clean
