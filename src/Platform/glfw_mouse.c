#include "../../include/src_include/Platform/glfw_mouse.h"

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
      st_window_user_data *data = glfwGetWindowUserPointer(window);
      if(data != NULL)
      {
            if(data->mouse != NULL)
            {
                  st_mouse *mouse = data->mouse;
                  mouse->scroll_x = xoffset;
                  if(mouse->scroll_x != 0)
                  {
                        mouse->active_scroll_x = true;
                  }

                  mouse->scroll_y = yoffset;
                  if(mouse->scroll_y != 0)
                  {
                        mouse->active_scroll_y = true;
                  }
            }
      }
      
}

void cursor_position_callback(GLFWwindow* window, double xpos, double ypos)
{
      st_window_user_data *data = glfwGetWindowUserPointer(window);
      if(data)
      {
            if(data->mouse)
            {
                  data->mouse->pos_x = xpos;
                  data->mouse->pos_y = ypos;
            }
      }
}

void click_button_callback(GLFWwindow *window, int button, int action, int mods)
{
      st_window_user_data *data = glfwGetWindowUserPointer(window);
      if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) 
      {
            double x, y;
            glfwGetCursorPos(window, &x, &y);
            data->mouse->last_clicker_pos_x = x;
            data->mouse->last_clicker_pos_y = y;
            
            data->mouse->click_code = LEFT_CLICK;
      }
      else if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE) 
      {
            printf("click gauche relaché\n");
            data->mouse->click_code = NONE_CLICK;
      }

      else if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS) 
      {
            double x, y;
            glfwGetCursorPos(window, &x, &y);
            data->mouse->last_clicker_pos_x = x;
            data->mouse->last_clicker_pos_y = y;
            
            data->mouse->click_code = RIGHT_CLICK;
      }
      else if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_RELEASE) 
      {
            printf("click droit relaché\n");
            data->mouse->click_code = NONE_CLICK;
      }

      else
      {
            data->mouse->click_code = NONE_CLICK;
      }
}

void link_mouse(st_mouse *mouse)
{
    // Liée la strucures des entrée dans la fenêtre pour le callback
    GLFWwindow *window = glfwGetCurrentContext();
    st_window_user_data *data = glfwGetWindowUserPointer(window);
    data->mouse = mouse;
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetCursorPosCallback(window, cursor_position_callback);
    glfwSetMouseButtonCallback(window, click_button_callback);
  
}