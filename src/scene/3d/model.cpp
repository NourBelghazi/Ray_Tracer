#include "scene/3d/model.h"

std::string Model::getTypeName() const {
	return "modele 3D";
}

void Model::customDraw(const ofBaseRenderer * renderer) const{
	model.draw(OF_MESH_FILL);
}

void Model::drawSelection() const {
	ofPushMatrix();
	ofMultMatrix(getGlobalTransformMatrix());
	ofPushStyle();
	ofSetColor(0, 170, 255);

	model.disableTextures();
	model.disableMaterials();

	glEnable(GL_POLYGON_OFFSET_LINE);
	glPolygonOffset(-1.0f, -1.0f);
	model.drawWireframe();
	glDisable(GL_POLYGON_OFFSET_LINE);

	model.enableTextures();
	model.enableMaterials();

	ofPopStyle();
	ofPopMatrix();
}

//probablement trop couteux
bool Model::isInside(const ofRectangle& area) const {
	glm::mat4 modelMatrix = getGlobalTransformMatrix() * model.getModelMatrix();

	for (unsigned int i = 0; i < model.getNumMeshes(); i++) {
		ofxAssimpMeshHelper & helper = model.getMeshHelper(i);
		glm::mat4 matrix = modelMatrix * helper.matrix;
		const std::vector<glm::vec3> & vertices = helper.cachedMesh.getVertices();

		for (unsigned int j = 0; j < vertices.size(); j++) {
			glm::vec3 world = glm::vec3(matrix * glm::vec4(vertices[j], 1.0f));

      //skip les sommets derriere la camera
			glm::vec3 toVertex = world - camera->getGlobalPosition();
			if (glm::dot(toVertex, camera->getLookAtDir()) <= 0)
				continue;

      glm::vec3 screen = camera->worldToScreen(world);

			if (area.inside(screen.x, screen.y))
				return true;
		}
	}

	return false;
}
