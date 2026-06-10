#################
##    CUB3D    ##
#################

# Binary
NAME := cub3D

# Toolchain
CC := cc
CFLAGS := -Wall -Wextra -Werror -std=c99
ifdef DEBUG
	CFLAGS += -g
endif

# Directories
SRC_DIR := src
OBJ_DIR := obj

DIRS :=	controls \
		engine \
		parsing \
		setup \
		utils

CONTROLS_FILES :=	controls.c \
					move.c

ENGINE_FILES :=	dda.c \
				minimap.c \
				raycast.c \
				render.c \
				texturing.c

PARSING_FILES :=	check_lines.c \
					check_map.c \
					parse_colors.c \
					parse_file.c \
					parse_map.c \
					parse_textures.c \
					read_file.c

SETUP_FILES :=	game_close.c \
				game_init.c \
				load_textures.c \
				player_init.c

UTILS_FILES :=	errors.c \
				free.c \
				is_id.c

# Sources
SRCS :=	$(SRC_DIR)/main.c \
		$(addprefix $(SRC_DIR)/controls/, $(CONTROLS_FILES)) \
		$(addprefix $(SRC_DIR)/engine/, $(ENGINE_FILES)) \
		$(addprefix $(SRC_DIR)/parsing/, $(PARSING_FILES)) \
		$(addprefix $(SRC_DIR)/setup/, $(SETUP_FILES)) \
		$(addprefix $(SRC_DIR)/utils/, $(UTILS_FILES))

# Build artifacts
OBJS := $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:%.o=%.d)

#####################
##    LIBRARIES    ##
#####################

# libft
LIBFT_DIR := libft
LIBFT := $(LIBFT_DIR)/libft.a

# minilibx directory (platform-dependent)
OS := $(shell uname -s)
ifeq ($(OS),Linux)
	MLX_DIR := minilibx-linux
	MLX := $(MLX_DIR)/libmlx.a
	MLX_LIBS := -lmlx -lXext -lX11 -lm -lz
	MLX_POSTBUILD := :
else ifeq ($(OS),Darwin)
	MLX_DIR := minilibx-macos
	MLX := $(MLX_DIR)/libmlx.dylib
	MLX_LIBS := -lmlx -lz -Wl,-rpath,@executable_path/$(MLX_DIR)
	MLX_POSTBUILD := install_name_tool -id @rpath/libmlx.dylib $(MLX)
else
    $(error Unsupported OS: $(OS))
endif

#######################
##    BUILD FLAGS    ##
#######################

INCLUDES := -Iinclude -I$(LIBFT_DIR)/include -I$(MLX_DIR)
LDFLAGS := -L$(LIBFT_DIR) -L$(MLX_DIR)
LDLIBS := -lft $(MLX_LIBS)

#################
##    RULES    ##
#################

all: $(NAME)

$(NAME): $(LIBFT) $(MLX) $(OBJS)
	@printf "\033[1;32m[LINKING] Build %s binary\033[m\n" "$@"
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) $(LDLIBS) -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -MMD -MP -c $< -o $@

$(LIBFT): FORCE
	@printf "\033[1;33mMake libft\033[m\n"
	$(MAKE) -C $(LIBFT_DIR) $(if $(DEBUG),DEBUG=1) --silent

FORCE:

$(MLX):
	@printf "\033[1;33mMake minilibx\033[m\n"
	$(MAKE) -C $(MLX_DIR) --silent
	$(MLX_POSTBUILD)

debug:
	@printf "\033[1;7;36m-> [DEBUG MODE] <-\033[m\n"
	$(MAKE) DEBUG=1

clean:
	@printf "\033[1;31mclean\033[m\n"
	$(RM) -r $(OBJ_DIR)
	@printf "\033[1;31mclean libft\033[m\n"
	$(MAKE) -C $(LIBFT_DIR) clean --silent
	@printf "\033[1;31mclean minilibx\033[m\n"
	$(MAKE) -C $(MLX_DIR) clean --silent

fclean: clean
	@printf "\033[1;31mfclean\033[m\n"
	$(RM) -r $(NAME)
	@printf "\033[1;31mfclean libft\033[m\n"
	$(MAKE) -C $(LIBFT_DIR) fclean --silent

re: fclean all

redebug: fclean debug

-include $(DEPS)

.PHONY:	all debug clean fclean re redebug FORCE
