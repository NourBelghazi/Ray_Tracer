// IFT3100 - effets de scene : profondeur de champ (critere 5.5) et filtres
#version 330

uniform mat4 modelViewProjectionMatrix;

in vec4 position;
in vec2 texcoord;

out vec2 uv;

void main()
{
  uv = texcoord;
  gl_Position = modelViewProjectionMatrix * position;
}
