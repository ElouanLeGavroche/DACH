#include "../../../include/src_include/Context/Model/model_main_menu_context.h"

void update_logic_main_menu(st_context *state, st_mouse *mouse, st_input *input)
{    
    // Géré les inputs
    if(input->release[KEY_UP] == true)
    {
        state->request.action = CONTEXT_ACTION_PUSH;
        state->request.target = C_GAME;

        input->release[KEY_UP] = false;
    }
    if(input->release[KEY_ESCAPE] == true)
    {   

        state->request.action = CONTEXT_ACTION_QUIT;
        state->request.target = C_MAIN_MENU;
        
        input->release[KEY_ESCAPE] = false;
    }

}

/*
void *enter(st_stack stack, st_context state)
{
    return NULL;
}
    */