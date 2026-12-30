#include "../../../include/src_include/Context/Model/model_game_context.h"

void update_logic_game(st_context *state, st_mouse *mouse, st_input *input)
{

    st_game_model *game_model = (st_game_model *)state->model;
    // Géré les inputs
    if(game_model->cmd.back_to_menu)
    {
        state->request.target = C_BACK;
        state->request.action = CONTEXT_ACTION_POP;

    }
    if(game_model->cmd.pause_menu)
    {
        state->request.action = CONTEXT_ACTION_PUSH;
        state->request.target = C_PAUSE_MENU;
        
        input->release[KEY_ESCAPE] = false; 
    }
    if(game_model->cmd.reload_context)
    {
        state->request.action = CONTEXT_ACTION_REPLACE;
        state->request.target = C_GAME;
    }

    // Déplacement de la caméra
    if(game_model->cmd.go_up)
    {
        move_camera(&state->render.camera, UP);
    }
    if(game_model->cmd.go_left)
    {
        move_camera(&state->render.camera, LEFT);
    }
    if(game_model->cmd.go_down)
    {
        move_camera(&state->render.camera, DOWN);
    }
    if(game_model->cmd.go_right)
    {
        move_camera(&state->render.camera, RIGHT);
    }
    if(game_model->cmd.turn_left)
    {
        //move_camera(&state->render.camera, ROTATE_L);
        state->render.camera.target = (state->render.camera.target <= 0.0f)? 45.0f + state->render.camera.target: state->render.camera.target;
    }
    if(game_model->cmd.turn_right)
    {
        //move_camera(&state->render.camera, ROTATE_R);
        state->render.camera.target = (state->render.camera.target >= -0.0f)? -45.0f + state->render.camera.target: state->render.camera.target;
    }
    if(state->render.camera.target != 0.0f)
    {
        move_camera(&state->render.camera, (state->render.camera.target > 0.0f) ? ROTATE_L : ROTATE_R);
    }

    st_ray ray2 = {0};
    ray_casting((tuple_int_duo){state->width, state->height}, *mouse, state->render.camera, &ray2);
    
    int i;
    
    float t = 0.0f;
    int axis = -1;
    bool hit;

    int num_tiles = game_model->country->size_x * game_model->country->size_y; 

    for (i = 0; i < num_tiles; i ++)
    {
        // Verifier les cases vides
        if(game_model->country->tiles[i].type != 0)
        {
            st_country *c = game_model->country;
            float cx = 2.0f * (i % c->size_x);   // centre en x
            float cz = 2.0f * (i / c->size_x);   // centre en z
            float h  = c->tiles[i].height;

            vec3 tile_min = { cx - 1.0f, h - 0.204f, cz - 1.0f };
            vec3 tile_max = { cx + 1.0f, h + 0.204f, cz + 1.0f };

            hit = ray_box(ray2, tile_min, tile_max, &t, &axis);
            if(hit != 0)
            {
                printf("touche=%d t=%f axe=%d\n", hit, t, axis);
                printf("Info de la tuile type : %d pos : (%f;%f)\n", c->tiles[i].type, cx, cz);

                // On enregistre dans le render la position du blocs séléctionner
                state->render.x = cx;
                state->render.y = cz;

                state->render.actuel = i;
            }

        }
        else
        {
            state->render.x = -1;
            state->render.y = -1;
        }

    }

    zoom_camera(&state->render.camera, mouse);  
    
    *game_model = reset_handle_input_game(*game_model);
}


void move_camera(st_camera *camera, int dir)
{
    switch (dir)
    {
    case DOWN:
        down(camera);
        break;

    case RIGHT:
        right(camera);
        break;

    case UP:
        up(camera);
        break;

    case LEFT:
        left(camera);
        break;

    case ROTATE_L:
        camera->target --;
        rotate(camera, -1.0f);

        break;
    
    case ROTATE_R:
        camera->target ++;
        rotate(camera, 1.0f);
        break;

    default:
        break;
    }

}

void zoom_camera(st_camera *camera, st_mouse *mouse)
{
    // Gestion du zoom
    if(mouse->active_scroll_y == true)
    {
        set_zoom(camera, mouse->scroll_y);
    }
    mouse->active_scroll_y = false;
}

mat4* init_map(int amount, st_loaded_tile_map *tiles)
{   
    int i;
    mat4 *positions = malloc(sizeof(mat4) * (amount));
    
    if(!positions)
    {
        fprintf(stderr, "Allocation échouer : %s\n", strerror(errno));
        return NULL;
    }
    
    int total = 0;
    for(i = 0; i < amount; i ++)
    {
        glm_mat4_identity(positions[total]);
        glm_translate(positions[total], (vec3){(float)tiles[i].x_indice * 2.0f, (float)tiles[i].height_value, (float)tiles[i].y_indice * 2.0f });
        total ++;
    }

    return positions;
}

st_game_model reset_handle_input_game(st_game_model model)
{

    memset(&model.cmd, false, sizeof(model.cmd));
    return model;
}

void handle_input_game(st_context *state, st_input *input)
{
    printf("ofkeoeoefkskfo\n");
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