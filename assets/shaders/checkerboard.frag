#version 330 core

out vec4 frag_color;

// In this shader, we want to draw a checkboard where the size of each tile is (size x size).
// The color of the top-left most tile should be "colors[0]" and the 2 tiles adjacent to it
// should have the color "colors[1]".

//TODO: (Req 1) Finish this shader.


uniform int size;

uniform vec3 colors[2];

void main(){
    // Determine which tile this fragment belongs to (use floor of frag coord / size)
    ivec2 tile = ivec2(floor(gl_FragCoord.xy / float(size)));
    int index = (tile.x + tile.y) & 1; // same as % 2 but often faster
    frag_color = vec4(colors[index], 1.0);
}