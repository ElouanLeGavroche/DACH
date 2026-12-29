#include "../../../include/src_include/Shared_tools/Math/ray_casting.h"

/*
Le principe du ray casting pour faire de la détéction de collision avec la souris est : 

1. Normaliser la position de la souris dans un espace [-1.0; 1.0] grâce à la taille de la fenêtre

2. Récupéré le point visé par la caméra en x et y en multipliant la view avec la proj de la caméra

3. Tracer un vecteur sur cette axe en prenant en compte Far_z Near_z

4. Ensuite, une fois le vecteur crée, lister tout les éléments avec lesquels je veux vérifier les collisions afin de faire un test AABB
*/

void ray_casting(tuple_int_duo size_window, st_mouse mouse, st_camera camera, st_ray *res)
{
    /* Étant très nul en math, je commente tout pour être sur de comprendre et de ne pas oublié ce que j'ai fait. */

      /**********************/
     /*   Normalisation    */
    /**********************/

    /* Définir les valeurs sur lesquelles seront borner les position x et y de la souris */
    tuple_float_duo norm = {-1.0, 1.0};
    /* Normaliser la position de la souris en x et en y */
    tuple_float_duo norm_mouse_pos;

    /* Formule de normalisation (valeur - min_valeur) / (max_valeur - min_valeur) * (max_born - min_born) + min_born */
    /* Les valeurs : */
    /* valeur = pos x ou y de la souris */
    /* min_valeur & max_valeur = la taille min et max d'un axe x ou y de la fenetre : ex x = [0; 1980] */
    /* max_bord & min_bord = la taille min et max défini plus haut avec norm_value */

    float amplitude = norm.b - norm.a;

    norm_mouse_pos.a = ((mouse.pos_x) / (size_window.a) * amplitude + norm.a);
    norm_mouse_pos.b = -((size_window.b - mouse.pos_y)/ (size_window.b) * (norm.a - norm.b) + norm.b);
      /**********************/
     /*   Viseur camera    */
    /**********************/

    /* Valeur normaliser du point que vise la caméra */
    mat4 pointed_by_camera;
    glm_mat4_identity(pointed_by_camera);

    /* Multiplier les deux matrices pour savoir où vont-elles*/
    glm_mat4_mul(camera.projection, camera.view, pointed_by_camera);

    /* Inverser la caméra */
    glm_mat4_inv(pointed_by_camera, pointed_by_camera);


    vec2 norm_mouse = {norm_mouse_pos.a, norm_mouse_pos.b};
    vec4 mouse_point = {norm_mouse[0], norm_mouse[1], -1.0f, 1.0f};

    vec4 world_point;
    glm_mat4_mulv(pointed_by_camera, mouse_point, world_point);

    // Récupéré les 3 premier float (x, y, z)
    glm_vec3_copy(world_point, res->origin);
    glm_vec3_negate_to(camera.front, res->direction);
    glm_vec3_normalize(res->direction);

    float t = camera.far_z;

}

bool ray_box(st_ray ray, vec3 box_min, vec3 box_max, float *t_hit, int *axis)
{
    float temp;
    float tmin = -FLT_MAX; 
    float tmax = FLT_MAX;
    int hit_axis = -1;
    
    int best = -1;
    int temp_best = -FLT_MAX;


    int i;
    // Accès sous forme de tableaux pour boucler proprement sur les 3 axes 
    float orig[3] = { ray.origin[0], ray.origin[1], ray.origin[2] };
    float dir[3]  = { ray.direction[0],    ray.direction[1],    ray.direction[2] };
    float bmin[3] = { box_min[0],    box_min[1],    box_min[2] };
    float bmax[3] = { box_max[0],    box_max[1],    box_max[2] };

    for (i = 0; i < 3; i++) 
    {

        // Calcul des intersections t1 et t2 avec les deux plans de l'axe i avec la formule 
        float t1 = (bmin[i] - orig[i]) / dir[i];
        float t2 = (bmax[i] - orig[i]) / dir[i];

        if (t1 > t2) 
        {
            temp = t1;
            t1 = t2;
            t2 = temp;
        }

        if (t1 > tmin) 
        {
            tmin = t1;
            hit_axis = i;
        }

        if (t2 < tmax) 
        {
            tmax = t2;
        }

        if (tmin > tmax) 
        {
            return false;
        }

        if(t1 > temp_best)
        {
            best = t1;
            temp_best = t1;
        }
    
    }

    if (tmax < 0.0f || best == -1) 
    {
        return false;
    }

    if (tmin < 0.0f) 
    {
        if (t_hit) *t_hit = tmax;
    } else 
    {
        if (t_hit) *t_hit = tmin;
    }

    if (axis) *axis = hit_axis;

    printf("Le minimum : %f\n", tmin);
    return true;
}