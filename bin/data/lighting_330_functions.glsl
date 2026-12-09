struct LightData
{
  float enabled;
  float type;
  vec4 ambient;
  vec4 diffuse;
  vec4 specular;
  vec4 position;
  float constantAttenuation;
  float linearAttenuation;
  float quadraticAttenuation;
  float spotCosCutoff;
  float spotExponent;
  vec3 spotDirection;
};

uniform LightData lights[8];
uniform vec4 global_ambient;
uniform float mat_shininess;

void computeLighting(vec3 normal, vec3 surface, int specular_model, out vec3 ambient, out vec3 diffuse, out vec3 specular)
{
  ambient = global_ambient.rgb;
  diffuse = vec3(0.0);
  specular = vec3(0.0);

  vec3 n = normalize(normal);
  vec3 v = normalize(-surface);

  for (int i = 0; i < 8; i++)
  {
    if (lights[i].enabled < 0.5)
      continue;

    ambient += lights[i].ambient.rgb;

    vec3 l;
    float factor = 1.0;

    if (lights[i].type > 0.5 && lights[i].type < 1.5)
    {
      l = normalize(lights[i].position.xyz);
    }
    else
    {
      vec3 to_light = lights[i].position.xyz - surface;
      float d = length(to_light);
      l = to_light / max(d, 0.0001);
      factor = 1.0 / (lights[i].constantAttenuation + lights[i].linearAttenuation * d + lights[i].quadraticAttenuation * d * d);

      if (lights[i].type > 1.5)
      {
        float spot = dot(normalize(lights[i].spotDirection), -l);
        if (spot < lights[i].spotCosCutoff)
          continue;
        factor *= pow(spot, lights[i].spotExponent);
      }
    }

    float n_dot_l = max(dot(n, l), 0.0);
    diffuse += lights[i].diffuse.rgb * n_dot_l * factor;

    if (n_dot_l > 0.0)
    {
      float s = 0.0;
      if (specular_model == 1)
        s = pow(max(dot(reflect(-l, n), v), 0.0), mat_shininess);
      if (specular_model == 2)
        s = pow(max(dot(n, normalize(l + v)), 0.0), mat_shininess);
      specular += lights[i].specular.rgb * s * factor;
    }
  }
}

// ---- rendu non realiste (critere 7.5) ----

// direction moyenne vers les lumieres actives, ponderee par leur intensite diffuse
vec3 mainLightDirection(vec3 surface)
{
  vec3 sum = vec3(0.0);
  for (int i = 0; i < 8; i++)
  {
    if (lights[i].enabled < 0.5 || lights[i].type < -0.5)
      continue;
    vec3 l = lights[i].type > 0.5 && lights[i].type < 1.5 ? lights[i].position.xyz : lights[i].position.xyz - surface;
    float weight = dot(lights[i].diffuse.rgb, vec3(0.333));
    if (length(l) > 0.0001)
      sum += normalize(l) * weight;
  }
  return length(sum) > 0.0001 ? normalize(sum) : vec3(0.0, 0.0, 1.0);
}

// contour : assombrit les pixels dont la normale est presque perpendiculaire a la vue
float silhouette(vec3 normal, vec3 surface)
{
  float facing = abs(dot(normalize(normal), normalize(-surface)));
  return smoothstep(0.06, 0.14, facing);
}

// cartoon (cel shading) : l'eclairage diffus est ramene a 4 paliers, le reflet a un aplat blanc
vec3 toonShade(vec3 normal, vec3 surface, vec3 base, vec3 ambient, vec3 diffuse, vec3 specular)
{
  float intensity = dot(diffuse, vec3(0.333));
  float level = intensity > 0.85 ? 1.0 : intensity > 0.5 ? 0.75 : intensity > 0.2 ? 0.5 : 0.3;
  float highlight = step(0.5, dot(specular, vec3(0.333)));
  vec3 color = base * (level + 0.25 * dot(ambient, vec3(0.333))) + vec3(highlight * 0.6);
  return mix(base * 0.08, color, silhouette(normal, surface));
}

// Gooch : le cote eclaire tire vers le jaune chaud, le cote ombre vers le bleu froid
vec3 goochShade(vec3 normal, vec3 surface, vec3 base, vec3 specular)
{
  vec3 n = normalize(normal);
  float t = (1.0 + dot(n, mainLightDirection(surface))) * 0.5;
  vec3 cool = vec3(0.0, 0.0, 0.55) + 0.25 * base;
  vec3 warm = vec3(0.3, 0.3, 0.0) + 0.5 * base;
  vec3 color = mix(cool, warm, t) + specular * 0.5;
  return mix(vec3(0.05), color, silhouette(normal, surface));
}
