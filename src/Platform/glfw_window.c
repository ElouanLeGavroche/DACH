#include "../../include/src_include/Platform/glfw_window.h"

static void error_callback(int code, const char *description)
{
    fprintf(stderr, "GLFW %d : %s\n", code, description);
}


int init_window(st_window_user_data *user_data, st_loaded_windows_data *window_data)
{
    // Charger les informations de la fenêtre dans le Json
    // Fichier    
    FILE *fp;
    char buffer[1024] = {'\0'};

    // Structures des différents éléments stocké dans le JSON
    struct json_object *parsed_json;
    struct json_object *size_x;
    struct json_object *size_y;
    struct json_object *frame_rate;

    // Variables des valeur à récuperer
    int size_x_value;
    int size_y_value;
    int frame_rate_value;

    fp = fopen(PATH_LOAD_GAME_DATA, "r");
    if(fp == NULL){
        printf("Fichier non trouvé\n");
        return RES_NULL_POINTER;
    }
    else{
        printf("fichier ouvert\n");
    }

    fread(buffer, 1024, 1, fp);
    fclose(fp);

    parsed_json = json_tokener_parse(buffer);

    // Parser la struct dans les sous structures adéquat 
    json_object_object_get_ex(parsed_json, "size_x", &size_x);
    json_object_object_get_ex(parsed_json, "size_y", &size_y);
    json_object_object_get_ex(parsed_json, "frame_rate", &frame_rate);

    size_x_value = json_object_get_int(size_x);
    size_y_value = json_object_get_int(size_y);
    frame_rate_value = json_object_get_int(frame_rate);

    
    //Vider la mémoire
    json_object_put(parsed_json);

    // Vérification de la cohérence des données récuperer
    if
    (
        !(
        (7680 > size_x_value && size_x_value > 352) &&
        (4320 > size_y_value && size_y_value > 240) &&
        (360 > frame_rate_value && frame_rate_value > 20)
        )    
    )
    
    {
        printf(" Valeur incohérente ! \n mise en place de valeur par défault : \n x:%d \n y:%d \n fps:%d \n",
        SCREEN_WITH_DEFAULT, SCREEN_HEIGHT_DEFAULT, SCREEN_FRAME_RATE_DEFAUL);
        
        size_x_value = SCREEN_WITH_DEFAULT;
        size_y_value = SCREEN_HEIGHT_DEFAULT;
        frame_rate_value = SCREEN_FRAME_RATE_DEFAUL;
    }


    window_data->size_x = size_x_value;
    window_data->size_y = size_y_value;
    window_data->frame_rate = frame_rate_value;
    
    user_data->window = window_data;

    glfwSetErrorCallback(error_callback);
    
    // Initialiser les informations récupéré
    if (!glfwInit())
        return RES_ERROR;
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow *window = glfwCreateWindow(window_data->size_x, window_data->size_y, "Douar ar c'hornôg", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        fprintf(stderr, "Erreur lors de la création de la fenêtre avec glfwCreateWindow.\nData de la fenêtre : \nx : %d\ny : %d\n", window_data->size_x, window_data->size_y);

        return RES_ERROR;
    }
    /* Make the window's context current */
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        glfwDestroyWindow(window);
        glfwTerminate();

        fprintf(stderr, "Failed to initialize GLAD\n");
        return RES_ERROR;
    }

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetWindowUserPointer(window, user_data);

    return RES_DONE;
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height){
    
    st_window_user_data *data = glfwGetWindowUserPointer(window);
    if(data != NULL)
    {
        
        if(data->window != NULL)
        {
            st_loaded_windows_data *window_parametr = data->window;

            window_parametr->size_x = width;
            window_parametr->size_y = height;

            gl_update_view_port(window_parametr->size_x, window_parametr->size_y);
        }
    }
}

void link_camera_with_user_pointer(st_camera *camera)
{
    GLFWwindow *window = glfwGetCurrentContext();

    if(camera == NULL)
    {
        fprintf(stderr, "Le pointeur de la caméra est null.\n");
    }
    else
    {
        st_window_user_data *data = glfwGetWindowUserPointer(window);
        data->camera = camera;
    }
}

void view_clear(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void view_swap(){
    // Récupéré le context openGL
    GLFWwindow *window = glfwGetCurrentContext();
    
    // Actualisation du swap
    glfwSwapBuffers(window);
}

void view_close_window(){
    GLFWwindow *window = glfwGetCurrentContext();
    
    glfwDestroyWindow(window);
    glfwTerminate();
}

int window_should_close(){
    if (glfwWindowShouldClose(glfwGetCurrentContext()))
    {
        return -1;
    }
    else
    {
        return 0;
    }
}


int get_width_window_size(st_loaded_windows_data window)
{
    return window.size_x;
}

int get_height_window_size(st_loaded_windows_data window)
{
    return window.size_y;
}