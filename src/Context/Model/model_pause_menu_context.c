#include "../../../include/src_include/Context/Model/model_pause_menu_context.h"

void update_logic_pause_menu(st_context *state, st_mouse *mouse, st_input *input)
{

    // Géré les inputs
    if(input->release[KEY_DOWN] == true)
    {
        state->request.target = C_BACK;
        state->request.action = CONTEXT_ACTION_POP;

        input->release[KEY_DOWN] = false;
    }
    if(input->release[KEY_ESCAPE] == true)
    {
        state->request.action = CONTEXT_ACTION_POP;
        state->request.target = C_GAME;
        
        input->release[KEY_ESCAPE] = false; 
    }

}
