#version 330

#pragma include "lighting_330_functions.glsl"

uniform mat4 modelViewMatrix;
uniform mat4 modelViewProjectionMatrix;
uniform mat4 normalMatrix;
uniform mat4 textureMatrix;
uniform vec2 mat_texcoord_scale;
uniform int shading_model;

in vec4 position;
in vec4 normal;
in vec2 texcoord;
in vec4 color;

out vec3 surface_position;
out vec3 surface_normal;
out vec2 surface_texcoord;
out vec4 surface_color;
out vec3 vertex_ambient;
out vec3 vertex_diffuse;
out vec3 vertex_specular;

void main()
{
  vec4 eye_position = modelViewMatrix * position;
  surface_position = eye_position.xyz / eye_position.w;
  surface_normal = normalize(mat3(normalMatrix) * normal.xyz);
  surface_texcoord = (textureMatrix * vec4(texcoord.x * mat_texcoord_scale.x, texcoord.y * mat_texcoord_scale.y, 0.0, 1.0)).xy;
  surface_color = color;

  vertex_ambient = vec3(0.0);
  vertex_diffuse = vec3(0.0);
  vertex_specular = vec3(0.0);
  if (shading_model == 1)
    computeLighting(surface_normal, surface_position, 1, vertex_ambient, vertex_diffuse, vertex_specular);

  gl_Position = modelViewProjectionMatrix * position;
}
