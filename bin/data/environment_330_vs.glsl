#version 330

uniform mat4 modelViewProjectionMatrix;

in vec4 position;
in vec4 normal;

out vec3 view_direction;

void main()
{
  view_direction = normal.xyz;
  gl_Position = modelViewProjectionMatrix * position;
}
