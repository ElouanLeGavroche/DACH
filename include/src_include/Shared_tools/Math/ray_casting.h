#ifndef RAY_CASTING
#define RAY_CASTING

#include <stdlib.h>
#include <stdio.h>

#include "../../../types.h"

void ray_casting(tuple_int_duo size_window, st_mouse mouse, st_camera camera, st_ray *res);
bool ray_box(st_ray ray, vec3 box_min, vec3 box_max, float *t_hit, int *axis);

#endif