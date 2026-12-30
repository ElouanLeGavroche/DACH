#include "../../../include/src_include/Context/Controller/controller_pause_menu_context.h"

typedef enum
{
    MAIN_GROUP
}e_group_name;

typedef enum
{
    BACKGROUND_PLANE
}e_elt_name;

int init_pause_menu(st_context *state)
{
    int res;

    printf("Initialisation du menu pause.\n");

    init_camera(&state->render.camera, 0.0f, 1000.0f, -1000.0f, 2.0f, 0.0f);
    init_camera_vector(&state->render.camera, (vec3){0.0f, 0.0f, 0.0f}, (vec3){0.0f, 0.0f, 1.0f}, (vec3){0.0f, 1.0f, 0.0f});
    init_camera_view(&state->render.camera);

    init_render_pause_menu(&state->render);

    st_shader *main_shader = new_shader("src/Shaders/shader_menu.vert", "src/Shaders/main_shader.frag");

    st_mesh *background_plane = new_plane(-1.0f, -1.0f, 2.0f, 2.0f);
    st_transform background_plane_trans = configure_transform((st_vec3){0.0, 0.0, 0.0}, (st_vec3){0.0, 0.0, 0.0}, (st_vec3){0.0, 0.0, 0.0});
    
    st_texture *background_plane_text = new_texture("ressources/images/background.png");

    res = add_group(&state->render, RENDER_GROUP_MESH, MAIN_GROUP);
    if(res != RES_DONE)
    {
        fprintf(stderr, "Erreur lors de la création du groupe.\n");
        return RES_ERROR;
    }

    st_render_group *group = get_group(state->render.groups, 0, state->render.nb_total_groups);
    
    res = create_an_object(BACKGROUND_PLANE, background_plane, background_plane_text, main_shader, background_plane_trans, group);
    if(res != RES_DONE)
    {
        fprintf(stderr, "Erreur lors de la création de l'objet.\n");
        return RES_ERROR;
    }

    printf("Menu pause initier.\n");

    return RES_DONE;
}

void controller_update_logic_pause_menu(st_context *state, st_mouse *mouse)
{
    update_logic_pause_menu(state, mouse);
}

void controller_update_render_pause_menu(st_render_data *render, double time)
{
    update_render_pause_menu(render, time);
}

void controller_update_input_pause_menu(st_context *state, st_input *input)
{
    if(!state || !input)
    {
        fprintf(stderr, "Entrée invalide.\n");
        return;
    }
    
    st_pause_menu_model *model = (st_pause_menu_model*)state->model;
    if(!model)
    {
        fprintf(stderr, "Erreur lors de la création de la variable tampon dans handle input.\n");
        return;
    }
    memset(&model->cmd, 0, sizeof model->cmd);

    if(input->release[KEY_DOWN] == true)
    {
        model->cmd.back_to_game = true;
        input->release[KEY_DOWN] = false;
    }
    if(input->release[KEY_ESCAPE] == true)
    {   
        model->cmd.back_to_game = true;
        input->release[KEY_ESCAPE] = false;
    }
}

st_pause_menu_model reset_handle_input_pause_menu(st_pause_menu_model model)
{

    memset(&model.cmd, false, sizeof(model.cmd));
    return model;
}

st_context* create_pause_menu_context()
{
    struct st_context *pause_menu_state = calloc(sizeof(st_context), sizeof(st_context));
    if(!pause_menu_state)
    {
        fprintf(stderr, "Allocation échouer : %s\n", strerror(errno));
        return NULL;
    }

    struct st_pause_menu_model *model = calloc(sizeof(st_pause_menu_model), sizeof(st_pause_menu_model));
    if(!model)
    {
        fprintf(stderr, "Allocation échouer : %s\n", strerror(errno));
        return NULL;
    }

    pause_menu_state->id = C_PAUSE_MENU;
    
    pause_menu_state->init_state = init_pause_menu;
    pause_menu_state->update_logic_context = controller_update_logic_pause_menu;
    pause_menu_state->update_render_context = controller_update_render_pause_menu;
    pause_menu_state->handle_input = controller_update_input_pause_menu;

    *model = reset_handle_input_pause_menu(*model);
    pause_menu_state->model = model;

    pause_menu_state->politicy.input_bellow = true;
    pause_menu_state->politicy.render_bellow = true;
    pause_menu_state->politicy.update_bellow = true;

    return pause_menu_state;
}