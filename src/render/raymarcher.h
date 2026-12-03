// Ray_Tracer/raymarcher.h
// Rendu de formes implicites (SDF) par raymarching dans un shader (critere 10.4).

#pragma once

#include "ofMain.h"

class RayMarcher
{
public:

  bool visible = false;

  void setup()
  {
    shader.load("raymarch_330_vs.glsl", "raymarch_330_fs.glsl");
    quad.setMode(OF_PRIMITIVE_TRIANGLE_STRIP);
    quad.addVertex(glm::vec3(-1.0f, -1.0f, 0.0f));
    quad.addVertex(glm::vec3(1.0f, -1.0f, 0.0f));
    quad.addVertex(glm::vec3(-1.0f, 1.0f, 0.0f));
    quad.addVertex(glm::vec3(1.0f, 1.0f, 0.0f));
  }

  void draw(const ofCamera & camera)
  {
    const ofRectangle viewport(0, 0, ofGetWidth(), ofGetHeight());
    const glm::mat4 inverse_view_projection = glm::inverse(camera.getModelViewProjectionMatrix(viewport));

    ofPushStyle();
    ofDisableDepthTest();
    ofDisableLighting();
    shader.begin();
    shader.setUniformMatrix4f("inverse_view_projection", inverse_view_projection);
    shader.setUniform3f("light_direction", glm::normalize(glm::vec3(0.5f, 0.8f, 0.3f)));
    quad.draw();
    shader.end();
    ofPopStyle();
  }

private:

  ofShader shader;
  ofMesh quad;
};
