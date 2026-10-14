#include "scene/3d/model.h"

std::string Model::getTypeName() const {
	return "modele 3D";
}

std::string Model::getVariantName(int variant) {
	switch (variant) {
	case 1:
		return "couleur unie";
	case 2:
		return "metal";
	case 3:
		return "texturee";
	case 4:
		return "gonflee";
	default:
		return "originale";
	}
}

void Model::customDraw(const ofBaseRenderer * renderer) const {
	drawVariant(false);
}

void Model::drawSelection() const {
	ofPushMatrix();
	ofMultMatrix(getGlobalTransformMatrix());
	ofPushStyle();
	ofSetColor(0, 170, 255);

	model->disableTextures();
	model->disableMaterials();

	glEnable(GL_POLYGON_OFFSET_LINE);
	glPolygonOffset(-1.0f, -1.0f);
	model->drawWireframe();
	glDisable(GL_POLYGON_OFFSET_LINE);

	model->enableTextures();
	model->enableMaterials();

	ofPopStyle();
	ofPopMatrix();
}

bool Model::isInside(const ofRectangle & area) const
{
	glm::mat4 matrix = getGlobalTransformMatrix() * model->getModelMatrix();
	glm::vec3 min = model->getSceneMin();
	glm::vec3 max = model->getSceneMax();

	ofRectangle bounds;
	bool found = false;

	for (int i = 0; i < 8; i++) {
		glm::vec3 corner(
			(i & 1) ? max.x : min.x,
			(i & 2) ? max.y : min.y,
			(i & 4) ? max.z : min.z);

		glm::vec3 world = glm::vec3(matrix * glm::vec4(corner, 1.0f));

		if (glm::dot(world - camera->getGlobalPosition(), camera->getLookAtDir()) <= 0)
			continue;

		glm::vec3 screen = camera->worldToScreen(world);
		if (!found) {
			bounds.set(screen.x, screen.y, 0, 0);
			found = true;
		} else {
			bounds.growToInclude(screen.x, screen.y);
		}
	}

	return found && bounds.intersects(area);
}

std::unique_ptr<SceneObject> Model::clone() const {
	auto copy = std::make_unique<Model>(*this);
	copy->selected = false;
	copy->name = name + " copie";
	float width = (model->getSceneMax().x - model->getSceneMin().x) * model->getScale().x * getScale().x;
	copy->move(width * 1.1f, 0, 0);

	return copy;
}
void Model::drawForPicking() const {
	ofPushMatrix();
	ofMultMatrix(getGlobalTransformMatrix());
	drawVariant(true);
	ofPopMatrix();
}
void Model::drawVariant(bool picking) const {
	if (variant == 0 && !picking) {
		model->draw(OF_MESH_FILL);
		return;
	}

	model->disableMaterials();
	model->disableTextures();
	model->disableColors();

	ofMaterial material;
	if (!picking) {
		switch (variant) {
		case 2:
			material.setAmbientColor(ofColor(50, 35, 10));
			material.setDiffuseColor(ofColor(120, 90, 25));
			material.setSpecularColor(ofColor(255, 230, 150));
			material.setShininess(90);
			break;

		default:
			material.setDiffuseColor(getFillColor());
			material.setSpecularColor(ofColor(40));
			material.setShininess(10);
			break;
		}
		material.begin();
	}

	model->draw(OF_MESH_FILL);

	if (!picking)
		material.end();

	model->enableColors();
	model->enableMaterials();
	model->enableTextures();
}
