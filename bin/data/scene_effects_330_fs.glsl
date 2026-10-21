// IFT3100 - effets de scene : profondeur de champ (critere 5.5) puis filtre optionnel.
// La profondeur est aussi recopiee a l'ecran pour que les contours de selection,
// dessines apres, restent caches derriere les objets.
#version 330

uniform sampler2D tex0;            // couleur de la scene (liee par ofFbo::draw)
uniform sampler2D depth_texture;   // profondeur de la scene
uniform vec2 texel_size;           // 1 / taille de l'image

uniform float near_clip;
uniform float far_clip;
uniform int is_ortho;

uniform int dof_enabled;
uniform float focus_distance;      // distance a laquelle la scene est nette
uniform float focus_range;         // distance au-dela de laquelle le flou est maximal
uniform float max_blur;            // rayon de flou maximal, en pixels
uniform int show_focus;            // 1 : colorer les zones floues (rouge avant, bleu arriere)
uniform int filter_mode;           // 0 aucun, 1 noir et blanc, 2 sepia, 3 inversion

in vec2 uv;
out vec4 fragment_color;

const int sample_count = 32;
const float golden_angle = 2.39996323;

// profondeur du tampon [0, 1] -> distance reelle a la camera
float linearDepth(vec2 p)
{
  float d = texture(depth_texture, p).r;
  if (is_ortho == 1)
    return near_clip + d * (far_clip - near_clip);
  // perspective : z_ndc = 2d - 1 ; distance = 2nf / (f + n - z_ndc (f - n))
  float z = d * 2.0 - 1.0;
  return 2.0 * near_clip * far_clip / (far_clip + near_clip - z * (far_clip - near_clip));
}

// cercle de confusion : 0 = net, 1 = flou maximal
// coc = min(1, |distance - distance nette| / plage)
float circleOfConfusion(vec2 p)
{
  return clamp(abs(linearDepth(p) - focus_distance) / focus_range, 0.0, 1.0);
}

vec3 depthOfField(vec3 center_color)
{
  float radius = circleOfConfusion(uv) * max_blur;
  if (radius < 0.5)
    return center_color;

  // echantillons repartis en spirale dans un disque (angle d'or) :
  // rayon_i = sqrt((i + 0.5) / N) x rayon   angle_i = i x 2.39996
  vec3 sum = center_color;
  float weight_sum = 1.0;
  for (int i = 0; i < sample_count; i++) {
    float r = sqrt((float(i) + 0.5) / float(sample_count)) * radius;
    float a = float(i) * golden_angle;
    vec2 p = uv + vec2(cos(a), sin(a)) * r * texel_size;

    // un echantillon ne compte que s'il est lui-meme assez flou pour "atteindre" ce pixel :
    // evite qu'un objet net deborde sur le fond flou
    float sample_radius = circleOfConfusion(p) * max_blur;
    float w = clamp(sample_radius - r + 1.0, 0.0, 1.0);
    sum += texture(tex0, p).rgb * w;
    weight_sum += w;
  }
  return sum / weight_sum;
}

vec3 applyFilter(vec3 c)
{
  // luminosite : L = 0.299 R + 0.587 G + 0.114 B
  float l = dot(c, vec3(0.299, 0.587, 0.114));
  if (filter_mode == 1)
    return vec3(l);
  if (filter_mode == 2)
    return clamp(vec3(
      dot(c, vec3(0.393, 0.769, 0.189)),
      dot(c, vec3(0.349, 0.686, 0.168)),
      dot(c, vec3(0.272, 0.534, 0.131))), 0.0, 1.0);
  if (filter_mode == 3)
    return vec3(1.0) - c;
  return c;
}

void main()
{
  vec3 color = texture(tex0, uv).rgb;

  // fond : aucun objet dessine (profondeur = 1) : le degrade, le sol et la grille,
  // dessines sans profondeur. Ils restent nets (pas de distance a la camera),
  // mais le filtre s'applique a toute l'image.
  bool is_background = texture(depth_texture, uv).r >= 0.9999;

  if (dof_enabled == 1 && !is_background)
    color = depthOfField(color);

  color = applyFilter(color);

  if (is_background) {
    fragment_color = vec4(color, 1.0);
    gl_FragDepth = 1.0;
    return;
  }

  if (dof_enabled == 1 && show_focus == 1) {
    // visualisation : rouge = devant la zone nette, bleu = derriere
    float coc = circleOfConfusion(uv);
    vec3 tint = linearDepth(uv) < focus_distance ? vec3(1.0, 0.25, 0.2) : vec3(0.2, 0.45, 1.0);
    color = mix(color, tint, coc * 0.6);
  }

  fragment_color = vec4(color, 1.0);
  gl_FragDepth = texture(depth_texture, uv).r;
}
