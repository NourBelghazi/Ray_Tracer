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
