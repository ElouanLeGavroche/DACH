#ifndef MODEL_MAIN_MENU
#define MODEL_MAIN_MENU

#include <stdio.h>

#include "../../../types.h"

void update_logic_main_menu(st_context *state, st_mouse *mouse, st_input *input);
void handle_input_main_menu(st_context *state, st_input *input);
st_main_menu_model reset_handle_input_main_menu(st_main_menu_model model);


#endif