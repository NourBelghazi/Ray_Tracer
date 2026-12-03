// IFT3100 - raymarching de formes implicites (critere 10.4)
#version 330

uniform mat4 inverse_view_projection;
uniform vec3 light_direction;

in vec2 ndc;

out vec4 fragColor;

const int max_steps = 256;
const float max_distance = 5000.0;
const float surface = 0.01;

float sdSphere(vec3 p, float r)
{
  return length(p) - r;
}

float sdBox(vec3 p, vec3 b)
{
  vec3 q = abs(p) - b;
  return length(max(q, 0.0)) + min(max(q.x, max(q.y, q.z)), 0.0);
}

float sdTorus(vec3 p, vec2 t)
{
  vec2 q = vec2(length(p.xz) - t.x, p.y);
  return length(q) - t.y;
}

float sdPlane(vec3 p)
{
  return p.y;
}

vec2 sceneDistance(vec3 p)
{
  vec2 result = vec2(sdPlane(p), 0.0);

  float d = sdSphere(p - vec3(-60.0, 20.0, 0.0), 20.0);
  if (d < result.x)
    result = vec2(d, 1.0);

  d = sdBox(p - vec3(0.0, 18.0, 0.0), vec3(18.0));
  if (d < result.x)
    result = vec2(d, 2.0);

  d = sdTorus(p - vec3(60.0, 8.0, 0.0), vec2(20.0, 8.0));
  if (d < result.x)
    result = vec2(d, 3.0);

  return result;
}

vec3 normalAt(vec3 p)
{
  const vec2 e = vec2(0.01, 0.0);
  return normalize(vec3(
    sceneDistance(p + e.xyy).x - sceneDistance(p - e.xyy).x,
    sceneDistance(p + e.yxy).x - sceneDistance(p - e.yxy).x,
    sceneDistance(p + e.yyx).x - sceneDistance(p - e.yyx).x));
}

float shadowAt(vec3 origin, vec3 direction)
{
  float result = 1.0;
  float t = 0.5;
  for (int i = 0; i < 64 && t < 500.0; i++)
  {
    float h = sceneDistance(origin + direction * t).x;
    if (h < surface)
      return 0.0;
    result = min(result, 8.0 * h / t);
    t += h;
  }
  return clamp(result, 0.0, 1.0);
}

vec3 colorOf(float id, vec3 p)
{
  if (id < 0.5)
  {
    float cell = mod(floor(p.x / 20.0) + floor(p.z / 20.0), 2.0);
    return mix(vec3(0.42), vec3(0.58), cell);
  }
  if (id < 1.5)
    return vec3(0.95, 0.55, 0.2);
  if (id < 2.5)
    return vec3(0.25, 0.5, 0.9);
  return vec3(0.3, 0.75, 0.45);
}

void main()
{
  vec4 near_point = inverse_view_projection * vec4(ndc, -1.0, 1.0);
  vec4 far_point = inverse_view_projection * vec4(ndc, 1.0, 1.0);
  vec3 origin = near_point.xyz / near_point.w;
  vec3 target = far_point.xyz / far_point.w;
  vec3 direction = normalize(target - origin);
  float limit = min(length(target - origin), max_distance);

  vec3 sky = mix(vec3(0.78, 0.84, 0.92), vec3(0.35, 0.5, 0.78), clamp(direction.y * 1.5, 0.0, 1.0));

  float t = 0.0;
  float hit_id = -1.0;
  vec2 h = vec2(max_distance, -1.0);
  for (int i = 0; i < max_steps; i++)
  {
    h = sceneDistance(origin + direction * t);
    if (h.x < max(surface, 0.001 * t))
    {
      hit_id = h.y;
      break;
    }
    t += h.x;
    if (t > limit)
      break;
  }
  if (hit_id < 0.0 && t <= limit && h.x < 0.01 * t)
    hit_id = h.y;

  if (hit_id < 0.0)
  {
    fragColor = vec4(sky, 1.0);
    return;
  }

  vec3 p = origin + direction * t;
  vec3 n = normalAt(p);
  vec3 l = normalize(light_direction);
  float diffuse = max(dot(n, l), 0.0) * shadowAt(p + n * 0.05, l);
  vec3 color = colorOf(hit_id, p) * (0.25 + 0.75 * diffuse);
  float fog = 1.0 - exp(-t * 0.0004);
  fragColor = vec4(mix(color, sky, fog), 1.0);
}
