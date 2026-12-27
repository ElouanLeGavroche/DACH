#ifndef CONSTANTES
#define CONSTANTES

typedef enum e_result
{
    RES_DONE,
    RES_ERROR,
    RES_FAILED_MALLOC,
    RES_FAILED_ASSIGNEMENT,
    RES_NULL_POINTER
}e_result;

#define PATH_FISEL_MAP "ressources/maps/fisel.json"

// Path vers fichiers
#define PATH_LOAD_GAME_DATA "data/configuration.json"


/** Format des fichiers data **/
// Window Info
#define SCREEN_WITH_DEFAULT 1024
#define SCREEN_HEIGHT_DEFAULT 768
#define SCREEN_FRAME_RATE_DEFAUL 60
#define DEFAULT_RATIO 3.0/4.0

#define TIME_PER_FRAME 1.0 / SCREEN_FRAME_RATE_DEFAUL
#define ENGINE_SPEED 60
#define TIME_PER_TICK 1.0 / ENGINE_SPEED

// Peux de chance que cela soit atteint
#define MAX_CONTEXT 64

#define MAX_ZOOM 2.0f
#define MIN_ZOOM 30.0f
#define DEFAULT_ZOOM 25.0f
#endif 