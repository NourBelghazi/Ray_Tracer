#version 330

#pragma include "lighting_330_functions.glsl"
#pragma include "environment_330_functions.glsl"

uniform sampler2D src_tex_unit0;
uniform float usingTexture;
uniform float usingColors;
uniform vec4 mat_ambient;
uniform vec4 mat_diffuse;
uniform vec4 mat_specular;
uniform vec4 mat_emissive;
uniform int shading_model;
uniform int environment_on;
uniform mat3 view_to_world;

in vec3 surface_position;
in vec3 surface_normal;
in vec2 surface_texcoord;
in vec4 surface_color;
in vec3 vertex_ambient;
in vec3 vertex_diffuse;
in vec3 vertex_specular;

out vec4 fragment_color;

void main()
{
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;

  if (shading_model == 1)
  {
    ambient = vertex_ambient;
    diffuse = vertex_diffuse;
    specular = vertex_specular;
  }
  else
  {
    int specular_model = 0;
    if (shading_model == 2)
      specular_model = 1;
    if (shading_model == 3)
      specular_model = 2;
    if (shading_model >= 4)
      specular_model = 2;
    computeLighting(surface_normal, surface_position, specular_model, ambient, diffuse, specular);
  }

  vec4 base = mat_diffuse;
  vec3 ambient_base = mat_ambient.rgb;
  float alpha = 1.0;

  if (usingColors > 0.5)
  {
    base = surface_color;
    ambient_base = base.rgb;
  }

  if (usingTexture > 0.5)
  {
    vec4 texel = texture(src_tex_unit0, surface_texcoord);
    if (usingColors > 0.5)
      base = texel * surface_color;
    else
      base = texel;
    ambient_base = base.rgb;
    alpha = base.a;
  }

  vec3 result = ambient * ambient_base + diffuse * base.rgb + specular * mat_specular.rgb + mat_emissive.rgb;

  // rendu non realiste (7.5)
  if (shading_model == 4)
    result = toonShade(surface_normal, surface_position, base.rgb, ambient, diffuse, specular);
  else if (shading_model == 5)
    result = goochShade(surface_normal, surface_position, base.rgb, specular);

  if (environment_on == 1)
  {
    vec3 n = normalize(surface_normal);
    vec3 r = reflect(normalize(surface_position), n);
    vec3 reflectance = vec3(0.0);
    if (shading_model != 0)
      reflectance = mat_specular.rgb;
    result += sampleEnvironment(view_to_world * n, 1.0) * base.rgb * (vec3(1.0) - reflectance);
    float blur = 1.0 - clamp(log2(max(mat_shininess, 1.0)) / 7.0, 0.0, 1.0);
    result += sampleEnvironment(view_to_world * r, blur) * reflectance;
    result = toneMap(result);
  }
  fragment_color = vec4(clamp(result, 0.0, 1.0), alpha);
}
