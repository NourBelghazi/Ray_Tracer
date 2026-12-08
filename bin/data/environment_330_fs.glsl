#version 330

#pragma include "environment_330_functions.glsl"

in vec3 view_direction;

out vec4 fragment_color;

void main()
{
  fragment_color = vec4(toneMap(sampleEnvironment(view_direction, 0.0)), 1.0);
}
