#version 330 core

// This shader is designed to work with "triangle.vert" and it receives an
// interpolated varying which represents the vertex color.

in Varyings {
    vec3 color;
} fs_in;

out vec4 frag_color;

// currently the shader just returns the interpalated color varying.
// However, we want to mix the color channels around. We can do this using a 
// color matrix which we will send to the shader as 3 uniforms: red, green, blue.
// Each of these 3 variables will be a vec4. To apply the channel mixing for a
// certain channel (e.g. red), we apply this linear transformation:
// frag_color.r = red.r * fs_in.color.r + red.g + fs_in.color.g + red.b + fs_in.color.b + red.a;
// However, this line is too long to write, so we can simplify it using a dot product
// (which is defined in the "dot" function).

//TODO: (Req 1) Finish this shader and apply the channel mixing using the "dot" function.
out vec4 frag_color;

// Each channel is represented by a vec4 that mixes r,g,b, and bias (a)
uniform vec4 red;
uniform vec4 green;
uniform vec4 blue;

void main(){
    vec4 in_color = vec4(fs_in.color, 1.0);

    // Compute each output channel by dot product with the corresponding vector.
    float r = dot(red, in_color);
    float g = dot(green, in_color);
    float b = dot(blue, in_color);

    frag_color = vec4(r, g, b, 1.0);
}