#include "../../../include/src_include/Context/Model/model_game_context.h"

void update_logic_game(st_context *state)
{

    st_game_model *game_model = (st_game_model *)state->model;
    // Géré les inputs
    if(state->inputs.release[KEY_DOWN] == true)
    {
        state->request.target = C_BACK;
        state->request.action = CONTEXT_ACTION_POP;

        state->inputs.release[KEY_DOWN] = false;
    }
    if(state->inputs.release[KEY_ESCAPE] == true)
    {
        state->request.action = CONTEXT_ACTION_PUSH;
        state->request.target = C_PAUSE_MENU;
        
        state->inputs.release[KEY_ESCAPE] = false; 
    }
    if(state->inputs.release[KEY_ENTER] == true)
    {
        state->request.action = CONTEXT_ACTION_REPLACE;
        state->request.target = C_GAME;
    }

    // Déplacement de la caméra
    if(state->inputs.down[KEY_Z] || state->inputs.pressed[KEY_Z])
    {
        move_camera(&state->render.camera, UP);
    }
    if(state->inputs.down[KEY_Q] || state->inputs.pressed[KEY_Q])
    {
        move_camera(&state->render.camera, LEFT);
    }
    if(state->inputs.down[KEY_S] || state->inputs.pressed[KEY_S])
    {
        move_camera(&state->render.camera, DOWN);
    }
    if(state->inputs.down[KEY_D] || state->inputs.pressed[KEY_D])
    {
        move_camera(&state->render.camera, RIGHT);
    }
    if(state->inputs.release[KEY_A])
    {
        //move_camera(&state->render.camera, ROTATE_L);
        state->render.camera.target = (state->render.camera.target <= 0.0f)? 45.0f + state->render.camera.target: state->render.camera.target;
        state->inputs.release[KEY_A] = false;
    }
    if(state->inputs.release[KEY_E])
    {
        //move_camera(&state->render.camera, ROTATE_R);
        state->render.camera.target = (state->render.camera.target >= -0.0f)? -45.0f + state->render.camera.target: state->render.camera.target;
        state->inputs.release[KEY_E] = false;
    }
    if(state->render.camera.target != 0.0f)
    {
        move_camera(&state->render.camera, (state->render.camera.target > 0.0f) ? ROTATE_L : ROTATE_R);
    }

    st_ray ray2 = {0};
    ray_casting((tuple_int_duo){state->width, state->height}, state->mouse, state->render.camera, &ray2);
    
    int i;
    int x, y;
    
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
                printf("Info de la tuile type : %d pos : (%d;%d)\n", c->tiles[i].type, cx, cz);

                // On enregistre dans le render la position du blocs séléctionner
                state->render.x = cx;
                state->render.y = cz;

                state->render.actuel = i;
            }
 
        }

    }
    


    zoom_camera(&state->render.camera, &state->mouse);    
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
        if(camera->ortho_size >= 3.0f && camera->ortho_size <= 25.0f)
            camera->ortho_size -= mouse->scroll_y;
        if(camera->ortho_size <= 3.0f)
            camera->ortho_size = 3.0f;
        if(camera->ortho_size >= 25.0f)
            camera->ortho_size = 25.0f;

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