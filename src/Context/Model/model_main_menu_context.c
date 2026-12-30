#include "../../../include/src_include/Context/Model/model_main_menu_context.h"

void update_logic_main_menu(st_context *state, st_mouse *mouse)
{    
    
    st_main_menu_model *main_menu_model = (st_main_menu_model*)state->model;
    
    if(main_menu_model->cmd.launch_game)
    {
        state->request.action = CONTEXT_ACTION_PUSH;
        state->request.target = C_GAME;
    }
    if(main_menu_model->cmd.exit_game)
    {   

        state->request.action = CONTEXT_ACTION_QUIT;
        state->request.target = C_MAIN_MENU;
    }

}


