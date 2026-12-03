// IFT3100 - raymarching de formes implicites (critere 10.4)
#version 330

in vec4 position;

out vec2 ndc;

void main()
{
  ndc = position.xy;
  gl_Position = vec4(position.xy, 0.0, 1.0);
}
