#ifndef CONTROLLER_MAIN_MENU_CONTEXT
#define CONTROLLER_MAIN_MENU_CONTEXT

#include <stdio.h>

#include "../Model/model_main_menu_context.h"
#include "../View/view_main_menu_context.h"

#include "../../Core/context_group.h"
#include "../../Core/context_stack.h"
#include "../../Core/context_camera.h"
#include "../../Core/context_content.h"

#include "../../../types.h"
#include "../../../state.h"

st_context* create_main_menu_context();

int init_menu(st_context *state);
void controller_update_render_main_menu(st_render_data *render, double time);
void controller_update_logic_main_menu(st_context *state, st_mouse *mouse);
void controller_update_main_menu_input(st_context *state, st_input *input);

st_main_menu_model reset_handle_input_main_menu(st_main_menu_model model);



#endif
