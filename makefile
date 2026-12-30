CC=cc 
CPPFLAGS := -Iinclude -Iextern_lib  -MMD -MP
CFLAGS := -std=c17 -Wall -Wextra -Wshadow -g
LDLIBS := -lglfw -ljson-c -lm -lX11 -lpthread -lXrandr -ldl
INC=-I

#Nom de l'executable
EXEC=DACH
SAVE_EXEC=out/

#Lien des dossier
SRC=src/
SRC_CONTEXT=$(SRC)Context/
INCLUDE=include/
INCLUDE_SRC=include/src_include/

MODEL=$(SRC)Model/
CONTROLLER=$(SRC)Controller/
VIEW=$(SRC)View/

CORE=$(SRC)Core/
PLATFORM=$(SRC)Platform/
RENDERER=$(SRC)Renderer/
GAME=$(SRC)Game/

CONTEXT_MODEL=$(SRC_CONTEXT)Model/
CONTEXT_CONTROLLER=$(SRC_CONTEXT)Controller/
CONTEXT_VIEW=$(SRC_CONTEXT)View/

#Lien vers les outils
INCLUDE_TOOL=$(SRC)Shared_tools/
TRANSFORM_TOOL=$(INCLUDE_TOOL)Transform_openGL_values/
CONTEXT_TOOL=$(INCLUDE_TOOL)Context_tool/
LOAD_TOOLS=$(INCLUDE_TOOL)Load_tools/
MATH_TOOL=$(INCLUDE_TOOL)Math/

#Lien vers certain .c externe comme GLAD
EXTERN_INCLUDE=extern_lib/



all: $(SAVE_EXEC)$(EXEC)

#Création de l'executable
$(SAVE_EXEC)$(EXEC):\
	$(SRC)main.o\
	\
	$(EXTERN_INCLUDE)glad/glad.o\
	\
	$(TRANSFORM_TOOL)colors.o\
	\
	$(LOAD_TOOLS)load_shader.o\
	$(LOAD_TOOLS)load_obj_format.o\
	$(LOAD_TOOLS)load_image.o\
	\
	$(MATH_TOOL)ray_casting.o\
	\
	$(CORE)application.o\
	$(CORE)clock.o\
	$(CORE)context_stack.o\
	$(CORE)context_group.o\
	$(CORE)context_content.o\
	$(CORE)context_request.o\
	$(CORE)context_camera.o\
	$(CORE)result.o\
	\
	$(PLATFORM)glfw_input.o\
	$(PLATFORM)glfw_window.o\
	$(PLATFORM)glfw_mouse.o\
	$(PLATFORM)glfw_time.o\
	\
	$(GAME)country.o\
	\
	$(RENDERER)opengl_renderer.o\
	$(RENDERER)render_group.o\
	$(RENDERER)render_scene.o\
	$(RENDERER)renderer.o\
	\
	$(CONTEXT_CONTROLLER)controller_main_menu_context.o\
	$(CONTEXT_MODEL)model_main_menu_context.o\
	$(CONTEXT_VIEW)view_main_menu_context.o\
	\
	$(CONTEXT_CONTROLLER)controller_game_context.o\
	$(CONTEXT_MODEL)model_game_context.o\
	$(CONTEXT_VIEW)view_game_context.o\
	\
	$(CONTEXT_CONTROLLER)controller_pause_menu_context.o\
	$(CONTEXT_MODEL)model_pause_menu_context.o\
	$(CONTEXT_VIEW)view_pause_menu_context.o
	$(CC) -o $@ $^ $(CPPFLAGS) $(CFLAGS) $(LDLIBS)


-include $(shell find src extern_lib -name "*.d")
#Netoyer les .o
clean:
	rm -rf $(SRC)*.o $(SRC)*.d
	rm -rf $(MODEL)*.o $(MODEL)*.d
	rm -rf $(CONTROLLER)*.o $(CONTROLLER)*.d
	rm -rf $(VIEW)*.o $(VIEW)*.d
	rm -rf $(TRANSFORM_TOOL)*.o $(TRANSFORM_TOOL)*.d
	rm -rf $(CONTEXT_TOOL)*.o $(CONTEXT_TOOL)*.d
	rm -rf $(CONTEXT_CONTROLLER)*.o $(CONTEXT_CONTROLLER)*.d
	rm -rf $(CONTEXT_MODEL)*.o $(CONTEXT_MODEL)*.d
	rm -rf $(CONTEXT_VIEW)*.o $(CONTEXT_VIEW)*.d
	rm -rf $(UNSIGNED_INT_LIST)*.o $(UNSIGNED_INT_LIST)*.d
	rm -rf $(INT_LIST)*.o $(INT_LIST)*.d
	rm -rf $(FLOAT_LIST)*.o $(FLOAT_LIST)*.d
	rm -rf $(LOAD_TOOLS)*.o $(LOAD_TOOLS)*.d
	rm -rf $(EXTERN_INCLUDE)glad/*.o $(EXTERN_INCLUDE)glad/*.d
	rm -rf $(CORE)*.o $(CORE)*.d
	rm -rf $(PLATFORM)*.o $(PLATFORM)*.d
	rm -rf $(RENDERER)*.o $(RENDERER)*.d
	rm -rf $(MATH_TOOL)*.o $(MATH_TOOL)*.d
	rm -rf *.o
	rm -rf *.d
	rm -rf out/DACH
