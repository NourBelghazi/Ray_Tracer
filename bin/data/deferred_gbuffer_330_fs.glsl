#version 330

// Rendu en differe (10.2), passe 1 : remplissage du G-buffer.
// Chaque objet ecrit, pour chacun de ses pixels, sa couleur, sa position et sa normale
// (dans le repere de la camera) au lieu de calculer son eclairage.

uniform sampler2D src_tex_unit0;
uniform float usingTexture;
uniform float usingColors;
uniform vec4 mat_diffuse;
uniform vec4 mat_specular;
uniform vec4 mat_emissive;
uniform float mat_shininess;
uniform int unlit;   // 1 : surface affichee telle quelle (marqueurs des lumieres)

in vec3 surface_position;
in vec3 surface_normal;
in vec2 surface_texcoord;
in vec4 surface_color;

layout(location = 0) out vec4 g_albedo;     // rgb : couleur, a : 1 si un objet couvre le pixel
layout(location = 1) out vec4 g_position;   // xyz : position, w : brillance
layout(location = 2) out vec4 g_normal;     // xyz : normale, w : 0 non eclaire, sinon 0.1 + reflectance speculaire

void main()
{
  vec4 base = mat_diffuse;
  if (usingColors > 0.5)
    base = surface_color;
  if (usingTexture > 0.5)
    base = texture(src_tex_unit0, surface_texcoord) * (usingColors > 0.5 ? surface_color : vec4(1.0));
  if (base.a < 0.1)
    discard;

  g_albedo = vec4(base.rgb + mat_emissive.rgb, 1.0);
  g_position = vec4(surface_position, mat_shininess);
  float specular = dot(mat_specular.rgb, vec3(0.333));
  g_normal = vec4(normalize(surface_normal), unlit == 1 ? 0.0 : 0.1 + 0.9 * specular);
}
