#include "../../../include/src_include/Context/Model/model_main_menu_context.h"

void update_logic_main_menu(st_context *state, st_mouse *mouse, st_input *input)
{    
    
    st_main_menu_model *model = (st_main_menu_model*)state->model;
    
    if(model->cmd.launch_game)
    {
        state->request.action = CONTEXT_ACTION_PUSH;
        state->request.target = C_GAME;
    }
    if(model->cmd.exit_game)
    {   

        state->request.action = CONTEXT_ACTION_QUIT;
        state->request.target = C_MAIN_MENU;
    }
}

void handle_input_main_menu(st_context *state, st_input *input)
{
    if(!state || !input)
    {
        fprintf(stderr, "Entrée invalide.\n");
        return;
    }
    
    st_main_menu_model *model = (st_main_menu_model*)state->model;
    if(!model)
    {
        fprintf(stderr, "Erreur lors de la création de la variable tampon dans handle input.\n");
        return;
    }
    if(input->release[KEY_UP] == true)
    {
        model->cmd.launch_game = true;
        input->release[KEY_UP] = false;
    }
    if(input->release[KEY_ESCAPE] == true)
    {   
        model->cmd.exit_game = true;
        input->release[KEY_ESCAPE] = false;
    }

}