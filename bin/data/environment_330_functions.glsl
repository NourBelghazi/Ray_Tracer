uniform sampler2D environment_map;
uniform float environment_exposure;

vec3 sampleEnvironment(vec3 direction, float blur)
{
  vec3 d = normalize(direction);
  float u = atan(d.z, d.x) / 6.28318530718 + 0.5;
  float v = acos(clamp(d.y, -1.0, 1.0)) / 3.14159265359;
  vec2 size = vec2(textureSize(environment_map, 0));
  float max_lod = max(log2(max(size.x, size.y)) - 3.0, 0.0);
  return textureLod(environment_map, vec2(u, v), blur * max_lod).rgb * environment_exposure;
}

vec3 toneMap(vec3 color)
{
  return vec3(1.0) - exp(-color);
}
