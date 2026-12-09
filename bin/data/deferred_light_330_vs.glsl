#version 330

// Rendu en differe (10.2), passe 2 : un rectangle qui couvre l'ecran

uniform mat4 modelViewProjectionMatrix;

in vec4 position;

void main()
{
  gl_Position = modelViewProjectionMatrix * position;
}
