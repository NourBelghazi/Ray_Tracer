#version 330

// Rendu en differe (10.2), passe 2 : eclairage.
// Pour chaque pixel de l'ecran, on relit dans le G-buffer la couleur, la position et la normale
// de la surface visible, puis on additionne la contribution de chaque lumiere (Blinn-Phong).
// Le cout depend du nombre de pixels x lumieres, pas du nombre d'objets de la scene.

const int max_lights = 64;

uniform sampler2D g_albedo;
uniform sampler2D g_position;
uniform sampler2D g_normal;
uniform vec2 resolution;
uniform int light_count;
uniform vec3 light_positions[max_lights];   // repere de la camera
uniform vec3 light_colors[max_lights];
uniform float light_radius;                 // portee : l'attenuation tombe a 0 a cette distance
uniform vec3 key_direction;                 // lumiere douce venant de la camera
uniform int show_buffers;                   // 1 : les 3 images du G-buffer et le resultat en 4 cadrans

out vec4 fragment_color;

vec3 lightPixel(vec3 albedo, vec4 position, vec4 normal)
{
  if (normal.w < 0.05)
    return albedo;   // surface non eclairee : sa couleur telle quelle

  vec3 n = normalize(normal.xyz);
  vec3 v = normalize(-position.xyz);
  float specular_strength = (normal.w - 0.1) / 0.9;
  float shininess = max(position.w, 1.0);

  vec3 color = albedo * 0.10 + albedo * 0.30 * max(dot(n, key_direction), 0.0);
  for (int i = 0; i < max_lights; i++) {
    if (i >= light_count)
      break;
    vec3 to_light = light_positions[i] - position.xyz;
    float d = length(to_light);
    if (d > light_radius)
      continue;
    vec3 l = to_light / d;
    float attenuation = 1.0 - d / light_radius;
    attenuation *= attenuation;
    float diffuse = max(dot(n, l), 0.0);
    float specular = diffuse > 0.0 ? pow(max(dot(n, normalize(l + v)), 0.0), shininess) * specular_strength : 0.0;
    color += light_colors[i] * (albedo * diffuse + vec3(specular)) * attenuation;
  }
  return color;
}

void main()
{
  vec2 uv = gl_FragCoord.xy / resolution;
  int view = 3;   // 0 couleur, 1 normales, 2 profondeur, 3 resultat
  if (show_buffers == 1) {
    view = (uv.x < 0.5 ? 0 : 1) + (uv.y >= 0.5 ? 0 : 2);
    uv = fract(uv * 2.0);
  }
  uv.y = 1.0 - uv.y;   // openFrameworks range les images du FBO a l'envers de l'ecran

  vec4 albedo = texture(g_albedo, uv);
  if (albedo.a < 0.5) {
    // aucun objet : on laisse voir le fond (ou un fond sombre en mode cadrans)
    fragment_color = show_buffers == 1 ? vec4(0.06, 0.06, 0.07, 1.0) : vec4(0.0);
    return;
  }
  vec4 position = texture(g_position, uv);
  vec4 normal = texture(g_normal, uv);

  vec3 color;
  if (view == 0)
    color = albedo.rgb;
  else if (view == 1)
    color = normalize(normal.xyz) * 0.5 + 0.5;
  else if (view == 2)
    color = vec3(1.0 - clamp(-position.z / 800.0, 0.0, 1.0));
  else
    color = lightPixel(albedo.rgb, position, normal);
  fragment_color = vec4(clamp(color, 0.0, 1.0), 1.0);
}
