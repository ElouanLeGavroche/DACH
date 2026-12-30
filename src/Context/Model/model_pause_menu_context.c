#include "../../../include/src_include/Context/Model/model_pause_menu_context.h"

void update_logic_pause_menu(st_context *state, st_mouse *mouse)
{

    st_pause_menu_model *pause_menu_model = (st_pause_menu_model*)state->model;

    // Géré les inputs
    if(pause_menu_model->cmd.back_to_game)
    {
        state->request.target = C_BACK;
        state->request.action = CONTEXT_ACTION_POP;

    }
    if(pause_menu_model->cmd.back_to_game)
    {
        state->request.action = CONTEXT_ACTION_POP;
        state->request.target = C_GAME;
        
    }

}
