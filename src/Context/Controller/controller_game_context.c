#include "../../../include/src_include/Context/Controller/controller_game_context.h"

typedef enum
{
    TILE
}e_elt_name;

int init_game(st_context *state)
{
    printf("début de l'initiation\n");
    int res;

    // Paramètre de la caméra 
    init_camera(&state->render.camera, 30.0f, 1000.0f, -1000.0f, 33.0f, 45.0f);
    init_camera_vector(&state->render.camera, (vec3){2.0f, 2.0f, 2.0f}, (vec3){0.450f, 0.367, 0.450f}, (vec3){0.0f, 1.0f, 0.0f});
    init_camera_view(&state->render.camera);
    set_default_zoom(&state->render.camera);
    
    // Initialiser le rendu --------------------------------------------------------------------------------------------
    state->render.nb_groups = 0;
    state->render.nb_total_groups = 0;

    // CREATION DU MONDE    --------------------------------------------------------------------------------------------

    /* Charger la carte */
    st_game_model *model = state->model;
    model->country = better_load_map("ressources/maps/fisel_v2.json");
    /* Parser la carte avant de l'envoyer au gpu */
    st_parsed_country *better_map = parse_country_data_for_gpu(model->country);

    /* On génère les données nécéssaire pour le GPU */
    res = create_render_world(state, better_map);
    if(res != RES_DONE)
    {
        fprintf(stderr, "Erreur lors de la création de la map.\n");
        return RES_ERROR;
    }

    // On passe la caméra dans la fenêtre pour les callbacks
    GLFWwindow *window = glfwGetCurrentContext();

    st_window_user_data *data = glfwGetWindowUserPointer(window);
    data->camera = &state->render.camera;
    
    printf("Context jeu initier\n");

    return RES_DONE;
}

void controller_update_logic_game(st_context *state, st_mouse *mouse)
{
    update_logic_game(state, mouse);
}

void controller_update_render_game(st_render_data *render, double time)
{
    update_render_game(render, time);
}

void controller_update_game_input(st_context *state, st_input *input)
{
    if(!state || !input)
    {
        fprintf(stderr, "Entrée invalide.\n");
        return;
    }
    
    st_game_model *model = (st_game_model*)state->model;
    if(!model)
    {
        fprintf(stderr, "Erreur lors de la création de la variable tampon dans handle input.\n");
        return;
    }
    memset(&model->cmd, 0, sizeof model->cmd);
    
    if(input->release[KEY_DOWN] == true)
    {
        model->cmd.back_to_menu = true;

        input->release[KEY_DOWN] = false;
    }
    if(input->release[KEY_ESCAPE] == true)
    {
        model->cmd.pause_menu = true;
        
        input->release[KEY_ESCAPE] = false; 
    }
    if(input->release[KEY_ENTER] == true)
    {
        model->cmd.reload_context = true;

        input->release[KEY_ENTER] = false; 
    }

    // Déplacement de la caméra
    if(input->down[KEY_Z] || input->pressed[KEY_Z])
    {
        model->cmd.go_up = true;
    }
    if(input->down[KEY_Q] || input->pressed[KEY_Q])
    {
        model->cmd.go_left = true;
    }
    if(input->down[KEY_S] || input->pressed[KEY_S])
    {
        model->cmd.go_down = true;
    }
    if(input->down[KEY_D] || input->pressed[KEY_D])
    {
        model->cmd.go_right = true;
    }
    if(input->release[KEY_A])
    {
        
        model->cmd.turn_left = true;

        input->release[KEY_A] = false;
    }
    if(input->release[KEY_E])
    {
        model->cmd.turn_right = true;

        input->release[KEY_E] = false;
    }
    
}

/**
 * VERSION QUICK & DIRTY TEMPORAIRE !!
 */
int create_render_world(st_context *state, st_parsed_country *country)
{
    // Solution dirty pour que ce soit prêt se soir, il faudra refaire quelque chose de plus propre
    // Avec un .json qui sert de dicto
    if(!country)
    {
        fprintf(stderr, "La carte est null.\n");
        return RES_NULL_POINTER;
    }
    int i, res;

    char model[254];
    char vert[254];
    char frag[254];
    char texture[254];
    
    for(i = 0; i < country->nb_group; i ++)
    {
        bool empty = false;
        switch (country->groups[i].id)
        {
        case 1:
            strcpy(model, "ressources/tiles/tile.obj");
            strcpy(vert, "src/Shaders/main_shader.vert");
            strcpy(frag, "src/Shaders/main_shader.frag");
            strcpy(texture, "ressources/images/grass_test.jpg");

            break;
        case 2:
            strcpy(model, "ressources/tiles/tile.obj");
            strcpy(vert, "src/Shaders/main_shader.vert");
            strcpy(frag, "src/Shaders/main_shader.frag");
            strcpy(texture, "ressources/images/tank.jpg");

            break;
        default:
            empty = true;
            break;
        }
        printf("vide : %d, type : %d\n", empty, country->groups[i].id);
        if(!empty)
        {
            // CHARGER LES SHADERS ---------------------------------------------------------------------------------------------
            st_shader *shader = new_shader(vert, frag);
            if(!shader)
            {
                fprintf(stderr, "Erreur lors de la création d'un shader.\n");
                return RES_ERROR;
            }

            // CHARGER LES ELTS 3D ---------------------------------------------------------------------------------------------
            st_mesh *tile = new_object(model);
            if(!tile)
            {
                fprintf(stderr, "Erreur lors de la création d'une tile.\n");
                return RES_ERROR;
            }

            // CHARGER LES TEXTURES --------------------------------------------------------------------------------------------
            st_texture *grass_texture = new_texture(texture);
            if(!grass_texture)
            {
                fprintf(stderr, "Erreur lors de la création d'une texture.\n");
                return RES_ERROR;
            }

            // Creation du groupe du monde
            res = add_group(&state->render, RENDER_GROUP_INSTANCED_MESH, country->groups[i].id);
            if(res != RES_DONE)
            {
                fprintf(stderr, "Erreur lors de la création du groupe.\n");
                return RES_ERROR;
            }

            st_render_group *world_group = get_group(state->render.groups, country->groups[i].id, state->render.nb_groups);
            if(!world_group)
            {
                fprintf(stderr, "Groupe non trouvé.\n");
                return RES_ERROR;
            }

            // On crée l'objet qui sera instancier
            st_transform floor = configure_transform((st_vec3){0.0, 0.0, 0.0}, (st_vec3){0.0, 0.0, 0.0}, (st_vec3){0.0, 0.0, 0.0});
            create_an_object(TILE, tile, grass_texture, shader, floor, world_group);
            
            // Paramètre principaux du monde
            int world_size = country->groups[i].nb_blocks;
            mat4 *world_tile = init_map(country->groups[i].nb_blocks, country->groups[i].tiles);

            // Crée une variable tampon pour l'instanciation
            st_instanced *instenced_data = malloc(sizeof(st_instanced));
            create_an_instance(world_size, world_tile, instenced_data);

            // Initialisation du monde
            create_an_instance_GPU(instenced_data, world_tile, world_size, tile->VAO);

            // On attribue la valeur tampon à la structure
            st_instanced_mesh_group *instaced_group = (st_instanced_mesh_group *)world_group->data;
            instaced_group->st_instanced = *instenced_data;
            
            free(instenced_data);
            free(world_tile);

            instenced_data = NULL;
            world_tile = NULL;
        }
    }

    // On free map
    free(country->groups->tiles);
    free(country->groups);
    free(country);
    country = NULL;

    return RES_DONE;
}

st_context* create_game_context()
{
    struct st_context *game_state = calloc(sizeof(st_context), sizeof(st_context));
    if(!game_state)
    {
        fprintf(stderr, "Allocation échouer : %s\n", strerror(errno));
        return NULL;
    }

    struct st_game_model *model = calloc(sizeof(st_game_model), sizeof(st_game_model));
    if(!model)
    {
        fprintf(stderr, "Allocation échouer : %s\n", strerror(errno));
        return NULL;
    }
    
    game_state->id = C_GAME;
    
    game_state->init_state = init_game;
    game_state->update_logic_context = controller_update_logic_game;
    game_state->update_render_context = controller_update_render_game;
    game_state->handle_input = controller_update_game_input;

    game_state->politicy.input_bellow = true;
    game_state->politicy.render_bellow = false;
    game_state->politicy.update_bellow = false;

    game_state->render.groups = NULL;
    game_state->render.nb_groups = 0;
    game_state->render.nb_total_groups = 0;
    game_state->render.active = true;

    game_state->request.action = CONTEXT_ACTION_NONE;
    game_state->request.target = C_NONE;

    *model = reset_handle_input_game(*model);
    game_state->model = model;


    return game_state;
}


st_game_model reset_handle_input_game(st_game_model model)
{

    memset(&model.cmd, false, sizeof(model.cmd));
    return model;
}