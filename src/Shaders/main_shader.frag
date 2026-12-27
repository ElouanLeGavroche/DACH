#version 330 core

out vec4 frag_color;
  
in vec3 our_color;
in vec2 text_coord;
in vec3 mesh_pos;

flat in int hightlight;

uniform sampler2D our_texture;

void main()
{
    vec4 tex_color = texture(our_texture, text_coord);

    if(hightlight == 1)
    {
        vec3 outline_color = vec3(0.76, 0.84, 0.78);

        // Aze komprenn a ran surt
        if ( max(abs(mesh_pos.x), abs(mesh_pos.z)) > 0.95f)
        {
            frag_color = vec4(outline_color, 1.0);
        } 
        else 
        {
            frag_color = tex_color;
        }
    }
    else
    {
        frag_color = tex_color;
    }
}