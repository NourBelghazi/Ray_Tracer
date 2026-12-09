#include "scene/3d/model.h"
#include "color/convolution.h"

std::shared_ptr<ofShader> Model::lighting_shader;

std::string Model::getTypeName() const {
	return "Modèle 3D";
}

std::string Model::getVariantName(int variant) {
	switch (variant) {
	case 1:
		return "Couleur unie";
	case 2:
		return "Or";
	case 3:
		return "Cristal";
	case 4:
		return "Voxel";
	case 5:
		return "Texture capturée";
	default:
		return "Originale";
	}
}

std::string Model::getFinishName(int finish) {
	switch (finish) {
	case 0:
		return "Mat";
	case 2:
		return "Brillant";
	case 3:
		return "Miroir";
	case 4:
		return "Verre";
	default:
		return "Satiné";
	}
}

// materiaux classiques (7.2) : reflectances ambiante, diffuse et speculaire
// et exposant de brillance, d'apres la table de materiaux OpenGL classique
struct MaterialPreset {
	const char * name;
	float ambient[3];
	float diffuse[3];
	float specular[3];
	float shininess;   // fraction de 128
};

static const MaterialPreset material_presets[] = {
	{ "Aucun",            { 0, 0, 0 },                   { 0, 0, 0 },                   { 0, 0, 0 },                      0 },
	{ "Or",               { 0.247f, 0.200f, 0.075f },    { 0.752f, 0.606f, 0.226f },    { 0.628f, 0.556f, 0.366f },       0.4f },
	{ "Cuivre",           { 0.191f, 0.074f, 0.023f },    { 0.704f, 0.270f, 0.083f },    { 0.257f, 0.138f, 0.086f },       0.1f },
	{ "Chrome",           { 0.250f, 0.250f, 0.250f },    { 0.400f, 0.400f, 0.400f },    { 0.775f, 0.775f, 0.775f },       0.6f },
	{ "Jade",             { 0.135f, 0.223f, 0.158f },    { 0.540f, 0.890f, 0.630f },    { 0.316f, 0.316f, 0.316f },       0.1f },
	{ "Perle",            { 0.250f, 0.207f, 0.207f },    { 1.000f, 0.829f, 0.829f },    { 0.297f, 0.297f, 0.297f },       0.088f },
	{ "Plastique rouge",  { 0.050f, 0.000f, 0.000f },    { 0.500f, 0.000f, 0.000f },    { 0.700f, 0.600f, 0.600f },       0.25f },
	{ "Caoutchouc noir",  { 0.020f, 0.020f, 0.020f },    { 0.060f, 0.060f, 0.060f },    { 0.400f, 0.400f, 0.400f },       0.078f },
};

std::string Model::getMaterialName(int preset) {
	return material_presets[std::max(0, std::min(preset, material_count - 1))].name;
}

void Model::applyMaterial(ofMaterial & material, int preset) {
	const MaterialPreset & m = material_presets[std::max(0, std::min(preset, material_count - 1))];
	material.setAmbientColor(ofFloatColor(m.ambient[0], m.ambient[1], m.ambient[2]));
	material.setDiffuseColor(ofFloatColor(m.diffuse[0], m.diffuse[1], m.diffuse[2]));
	material.setSpecularColor(ofFloatColor(m.specular[0], m.specular[1], m.specular[2]));
	material.setShininess(std::max(1.0f, m.shininess * 128.0f));
}

ofColor Model::getMaterialColor(int preset) {
	const MaterialPreset & m = material_presets[std::max(0, std::min(preset, material_count - 1))];
	return ofFloatColor(m.diffuse[0], m.diffuse[1], m.diffuse[2]);
}

std::string Model::getTextureFilterName(int filter) {
	if (filter == 1)
		return "Trilinéaire";
	if (filter == 2)
		return "Anisotrope";
	return "Bilinéaire";
}

void Model::applyFinish(ofMaterial & material, int finish) {
	// reflet speculaire : mat = aucun, satine = faible et large, brillant = fort et serre
	switch (finish) {
	case 0:
		material.setSpecularColor(ofColor(0));
		material.setShininess(1);
		break;
	case 2:
		material.setSpecularColor(ofColor(255));
		material.setShininess(48);
		break;
	case 3:
		material.setSpecularColor(ofColor(255));
		material.setShininess(128);
		break;
	case 4:
		// verre : reflet tres serre ; la refraction est calculee par le lancer de rayons (9.3)
		material.setSpecularColor(ofColor(255));
		material.setShininess(96);
		break;
	default:
		material.setSpecularColor(ofColor(90));
		material.setShininess(6);
		break;
	}
}

void Model::resetMaterial() const {
	material.setDiffuseColor(ofFloatColor(0.8f, 0.8f, 0.8f, 1.0f));
	material.setAmbientColor(ofFloatColor(0.2f, 0.2f, 0.2f, 1.0f));
	material.setSpecularColor(ofFloatColor(0.0f, 0.0f, 0.0f, 1.0f));
	material.setEmissiveColor(ofFloatColor(0.0f, 0.0f, 0.0f, 1.0f));
	material.setShininess(0.2f);
	material.setCustomShader(lighting_shader);
}

void Model::drawOriginal() const {
	for (unsigned int m = 0; m < model->getNumMeshes(); m++)
		model->getMeshHelper(m).material.setCustomShader(lighting_shader);
	model->draw(OF_MESH_FILL);
}

void Model::drawGeometry() const {
	model->draw(OF_MESH_FILL);
}

void Model::drawGeometryWireframe() const {
	model->drawWireframe();
}

glm::mat4 Model::getLocalMatrix() const {
	return model->getModelMatrix();
}

void Model::getLocalBounds(glm::vec3 & min, glm::vec3 & max) const {
	min = model->getSceneMin();
	max = model->getSceneMax();
}

std::string Model::getColorModeName(int mode) {
	switch (mode) {
	case 1:
		return "Teinte";
	case 2:
		return "Remplissage";
	default:
		return "Couleurs du modèle";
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
	drawGeometryWireframe();
	glDisable(GL_POLYGON_OFFSET_LINE);

	model->enableTextures();
	model->enableMaterials();

	ofPopStyle();
	ofPopMatrix();
}

bool Model::isInside(const ofRectangle & area) const
{
	glm::mat4 matrix = getGlobalTransformMatrix() * getLocalMatrix();
	glm::vec3 min;
	glm::vec3 max;
	getLocalBounds(min, max);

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
	copy->detachCaches();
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
	if (variant == 0 && !picking && material_preset == 0) {
		drawOriginal();
		return;
	}

	model->disableMaterials();
	model->disableTextures();
	model->disableColors();

	resetMaterial();
	if (!picking) {
		switch (variant) {
		case 2:
			// or : reflet chaud et plus large pour qu'il soit visible meme sur des faces planes
			material.setAmbientColor(ofColor(70, 50, 15));
			material.setDiffuseColor(ofColor(170, 125, 35));
			material.setSpecularColor(ofColor(255, 235, 160));
			material.setShininess(25);
			break;
		case 3: {
			const ofColor fill = getFillColor();
			const ofColor tint = (color_mode == 2) ? fill : ofColor(255);
			material.setAmbientColor(ofColor(tint.r * 0.25f, tint.g * 0.25f, tint.b * 0.25f, 140));
			material.setDiffuseColor(ofColor(tint.r, tint.g, tint.b, 140));
			material.setSpecularColor(ofColor(255, 255, 255, 255));
			material.setShininess(120);
			break;
		}
		case 5:
			material.setDiffuseColor(ofColor(255));
			material.setSpecularColor(ofColor(30));
			material.setShininess(10);
			break;
		default:
			material.setDiffuseColor(getFillColor());
			applyFinish(material, finish);
			break;
		}
		// un materiau choisi (7.2) remplace la couleur et la finition des variantes simples
		if (material_preset > 0 && (variant == 0 || variant == 1))
			applyMaterial(material, material_preset);
		material.begin();
	}

	if (variant == 3) {
		if (!lowpoly_built)
			buildLowPoly();

		ofPushMatrix();
		ofMultMatrix(getLocalMatrix());
		if (picking) {
			lowpoly_mesh.disableColors();
			lowpoly_mesh.draw();
			lowpoly_mesh.enableColors();
		} else {
			ofFloatColor tint = (color_mode == 1) ? ofFloatColor(getFillColor()) : ofFloatColor(1, 1, 1, 1);
			tint.a = opacity;
			applyTint(lowpoly_mesh, lowpoly_colors, lowpoly_tint, tint);
			if (color_mode == 2)
				lowpoly_mesh.disableColors();
			glEnable(GL_BLEND);
			glBlendColor(0.0f, 0.0f, 0.0f, opacity);
			glBlendFunc(GL_CONSTANT_ALPHA, GL_ONE_MINUS_CONSTANT_ALPHA);
			glDepthMask(GL_FALSE);
			glEnable(GL_CULL_FACE);

      glBlendColor(0.0f, 0.0f, 0.0f, opacity * 0.5f); 
			glCullFace(GL_FRONT);
			lowpoly_mesh.draw();
			glBlendColor(0.0f, 0.0f, 0.0f, opacity); 
			glCullFace(GL_BACK);
			lowpoly_mesh.draw();

			lowpoly_mesh.disableColors(); 
			glBlendColor(0.0f, 0.0f, 0.0f, 0.35f); 
			glBlendFunc(GL_CONSTANT_ALPHA, GL_ONE); 
			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
			lowpoly_mesh.draw();
			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

      updateRim();
			material.end(); 
			glBlendColor(0.0f, 0.0f, 0.0f, 0.8f); 
			glBlendFunc(GL_CONSTANT_ALPHA, GL_ONE); 
			rim_mesh.draw();
			material.begin(); 
			glDisable(GL_CULL_FACE);
			glDepthMask(GL_TRUE);
			ofEnableAlphaBlending(); 
			lowpoly_mesh.enableColors();
		}
		ofPopMatrix();
	} else if (variant == 4) {
		if (!voxel_built)
			buildVoxel();

		ofPushMatrix();
		ofMultMatrix(getLocalMatrix());
		if (picking) {
			voxel_mesh.disableColors();
			voxel_mesh.draw();
			voxel_mesh.enableColors();
		} else {
			const ofFloatColor tint = (color_mode == 1) ? ofFloatColor(getFillColor()) : ofFloatColor(1, 1, 1, 1);
			applyTint(voxel_mesh, voxel_colors, voxel_tint, tint);
			if (color_mode == 2)
				voxel_mesh.disableColors();
			voxel_mesh.draw();
			voxel_mesh.enableColors();
		}
		ofPopMatrix();
	} else if (variant == 5) {
		if (!fabric_built)
			buildFabric();

		ofPushMatrix();
		ofMultMatrix(getLocalMatrix());
		if (picking || !captured_texture.isAllocated()) {
			fabric_mesh.draw();
		} else {
			const ofFloatColor tint = (color_mode == 1) ? ofFloatColor(getFillColor()) : ofFloatColor(1, 1, 1, 1);
			applyFabricTint(tint);
			if (texture_filter == 0)
				captured_texture.setTextureMinMagFilter(GL_LINEAR, GL_LINEAR);
			else
				captured_texture.setTextureMinMagFilter(GL_LINEAR_MIPMAP_LINEAR, GL_LINEAR);
			float anisotropy = 1.0f;
			if (texture_filter == 2)
				glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, &anisotropy);
			const GLenum target = captured_texture.getTextureData().textureTarget;
			glBindTexture(target, captured_texture.getTextureData().textureID);
			glTexParameterf(target, GL_TEXTURE_MAX_ANISOTROPY_EXT, anisotropy);
			glBindTexture(target, 0);
			captured_texture.bind();
			fabric_mesh.draw();
			captured_texture.unbind();
		}
		ofPopMatrix();
	} else {
		drawGeometry();
	}

	if (!picking)
		material.end();

	model->enableColors();
	model->enableMaterials();
	model->enableTextures();
}

std::vector<glm::vec3> Model::collectMeshTriangles(unsigned int mesh_index) const {
	std::vector<glm::vec3> triangles;
	if (mesh_index >= model->getNumMeshes())
		return triangles;

	const ofMesh mesh = model->getCurrentAnimatedMesh(mesh_index);
	const glm::mat4 matrix = model->getMeshHelper(mesh_index).matrix;
	if (mesh.hasIndices())
		for (ofIndexType i : mesh.getIndices())
			triangles.push_back(glm::vec3(matrix * glm::vec4(mesh.getVertex(i), 1.0f)));
	else
		for (ofIndexType k = 0; k < mesh.getNumVertices(); k++)
			triangles.push_back(glm::vec3(matrix * glm::vec4(mesh.getVertex(k), 1.0f)));
	return triangles;
}

std::vector<glm::vec3> Model::collectTriangles(std::vector<ofFloatColor> * colors) const {
	std::vector<glm::vec3> triangles;
	if (colors)
		colors->clear();

	for (unsigned int m = 0; m < model->getNumMeshes(); m++) {
		const ofMesh mesh = model->getCurrentAnimatedMesh(m);
		ofxAssimpMeshHelper & helper = model->getMeshHelper(m);
		const glm::mat4 matrix = helper.matrix; 

		ofPixels pixels;
		bool use_texture = false;
		bool arb = false;
		ofFloatColor mesh_color = getFillColor();
		if (colors) {
			if (helper.hasTexture() && mesh.hasTexCoords()) {
				ofTexture & texture = helper.getTextureRef();
				texture.readToPixels(pixels);
				use_texture = pixels.isAllocated();
				arb = texture.getTextureData().textureTarget == GL_TEXTURE_RECTANGLE_ARB;
			}
			if (!use_texture)
				mesh_color = helper.material.getDiffuseColor();
		}

		auto colorOf = [&](ofIndexType k) {
			if (!use_texture)
				return mesh_color;
			glm::vec2 uv = mesh.getTexCoord(k);
			if (arb)
				uv /= glm::vec2(pixels.getWidth(), pixels.getHeight());
			const float u = uv.x - std::floor(uv.x);
			const float v = uv.y - std::floor(uv.y);
			const int x = static_cast<int>(u * (pixels.getWidth() - 1));
			const int y = static_cast<int>(v * (pixels.getHeight() - 1));
			return ofFloatColor(pixels.getColor(x, y));
		};

		auto add = [&](ofIndexType k) {
			triangles.push_back(glm::vec3(matrix * glm::vec4(mesh.getVertex(k), 1.0f)));
			if (colors)
				colors->push_back(colorOf(k));
		};

		if (mesh.hasIndices())
			for (ofIndexType i : mesh.getIndices())
				add(i);
		else
			for (ofIndexType k = 0; k < mesh.getNumVertices(); k++)
				add(k);
	}
	return triangles;
}

void Model::buildVoxel() const {
	voxel_mesh.clear();
	voxel_mesh.setMode(OF_PRIMITIVE_TRIANGLES);
	voxel_built = true;

	std::vector<ofFloatColor> colors;
	std::vector<glm::vec3> triangles = collectTriangles(&colors);
	if (triangles.size() < 3)
		return;

	glm::vec3 min = triangles[0];
	glm::vec3 max = triangles[0];
	for (const glm::vec3 & p : triangles) {
		min = glm::min(min, p);
		max = glm::max(max, p);
	}

	const glm::vec3 extent = max - min;
	const float size = std::max({ extent.x, extent.y, extent.z }) / 40.0f;
	if (size <= 0)
		return;

	using Cell = std::tuple<int, int, int>;
	struct Voxel {
		glm::vec3 color_sum = glm::vec3(0.0f);
		int count = 0;
	};
	std::map<Cell, Voxel> voxels;
	auto addPoint = [&](const glm::vec3 & p, const glm::vec3 & color) {
		glm::ivec3 i = glm::ivec3(glm::floor((p - min) / size));
		Voxel & v = voxels[Cell(i.x, i.y, i.z)];
		v.color_sum += color;
		v.count++;
	};

	for (size_t t = 0; t + 2 < triangles.size(); t += 3) {
		const glm::vec3 & A = triangles[t];
		const glm::vec3 & B = triangles[t + 1];
		const glm::vec3 & C = triangles[t + 2];
		const glm::vec3 cA(colors[t].r, colors[t].g, colors[t].b);
		const glm::vec3 cB(colors[t + 1].r, colors[t + 1].g, colors[t + 1].b);
		const glm::vec3 cC(colors[t + 2].r, colors[t + 2].g, colors[t + 2].b);

		const float longest = std::max({ glm::length(B - A), glm::length(C - B), glm::length(A - C) });
		const int steps = std::min(16, std::max(1, static_cast<int>(std::ceil(longest / (size * 0.5f)))));

		for (int u = 0; u <= steps; u++) {
			for (int w = 0; u + w <= steps; w++) {
				const float a = static_cast<float>(u) / steps;
				const float b = static_cast<float>(w) / steps;
				addPoint(A + a * (B - A) + b * (C - A), cA + a * (cB - cA) + b * (cC - cA));
			}
		}
	}

	ofMesh box = ofMesh::box(size, size, size, 1, 1, 1);

	for (const auto & entry : voxels) {
		const Cell & cell = entry.first;
		const Voxel & v = entry.second;

		const glm::vec3 index(std::get<0>(cell), std::get<1>(cell), std::get<2>(cell));
		const glm::vec3 center = min + (index + 0.5f) * size;
		const glm::vec3 rgb = v.color_sum / static_cast<float>(v.count);
		const ofFloatColor color(rgb.r, rgb.g, rgb.b, 1.0f);

		for (ofIndexType i : box.getIndices()) {
			voxel_mesh.addVertex(box.getVertex(i) + center);
			voxel_mesh.addNormal(box.getNormal(i));
			voxel_mesh.addColor(color);
		}
	}

	voxel_colors = voxel_mesh.getColors();
	voxel_tint = ofFloatColor(1, 1, 1, 1);
}
void Model::buildLowPoly() const {
	lowpoly_mesh.clear();
	lowpoly_mesh.setMode(OF_PRIMITIVE_TRIANGLES);
	lowpoly_built = true;

	std::vector<ofFloatColor> colors;
	std::vector<glm::vec3> triangles = collectTriangles(&colors);
	if (triangles.size() < 3)
		return;

	glm::vec3 min = triangles[0];
	glm::vec3 max = triangles[0];
	for (const glm::vec3 & p : triangles) {
		min = glm::min(min, p);
		max = glm::max(max, p);
	}

	const glm::vec3 extent = max - min;
	const float size = std::max({ extent.x, extent.y, extent.z }) / 25.0f;
	if (size <= 0)
		return;

	using Cell = std::tuple<int, int, int>;
	auto cellOf = [&](const glm::vec3 & p) {
		glm::ivec3 i = glm::ivec3(glm::floor((p - min) / size));
		return Cell(i.x, i.y, i.z);
	};

	struct Cluster {
		glm::vec3 sum = glm::vec3(0.0f);
		glm::vec3 color_sum = glm::vec3(0.0f);
		int count = 0;
	};
	std::map<Cell, Cluster> clusters;
	for (size_t k = 0; k < triangles.size(); k++) {
		Cluster & c = clusters[cellOf(triangles[k])];
		c.sum += triangles[k];
		c.color_sum += glm::vec3(colors[k].r, colors[k].g, colors[k].b);
		c.count++;
	}

	auto average = [&](const Cell & cell) {
		const Cluster & c = clusters[cell];
		return c.sum / static_cast<float>(c.count);
	};
	auto averageColor = [&](const Cell & cell) {
		const Cluster & c = clusters[cell];
		return c.color_sum / static_cast<float>(c.count);
	};

	std::set<std::array<Cell, 3>> done;
	for (size_t t = 0; t + 2 < triangles.size(); t += 3) {
		const Cell ca = cellOf(triangles[t]);
		const Cell cb = cellOf(triangles[t + 1]);
		const Cell cc = cellOf(triangles[t + 2]);

		if (ca == cb || cb == cc || ca == cc)
			continue;

		std::array<Cell, 3> key = { ca, cb, cc };
		std::sort(key.begin(), key.end());
		if (!done.insert(key).second)
			continue;

		const glm::vec3 A = average(ca);
		const glm::vec3 B = average(cb);
		const glm::vec3 C = average(cc);

		glm::vec3 normal = glm::cross(B - A, C - A);
		const float length = glm::length(normal);
		if (length <= 0)
			continue;
		normal /= length;

		const glm::vec3 rgb = (averageColor(ca) + averageColor(cb) + averageColor(cc)) / 3.0f;
		const ofFloatColor face_color(rgb.r, rgb.g, rgb.b, 1.0f);

		for (const glm::vec3 & p : { A, B, C }) {
			lowpoly_mesh.addVertex(p);
			lowpoly_mesh.addNormal(normal);
			lowpoly_mesh.addColor(face_color);
		}
	}
	lowpoly_colors = lowpoly_mesh.getColors();
	lowpoly_tint = ofFloatColor(1, 1, 1, 1);
	rim_mesh = lowpoly_mesh;
}

void Model::applyTint(ofVboMesh & mesh, const std::vector<ofFloatColor> & base, ofFloatColor & current, const ofFloatColor & tint) const {
	if (tint == current)
		return;
	current = tint;

	std::vector<ofFloatColor> & colors = mesh.getColors();
	for (size_t k = 0; k < colors.size() && k < base.size(); k++)
		colors[k] = ofFloatColor(base[k].r * tint.r, base[k].g * tint.g, base[k].b * tint.b, base[k].a * tint.a);
}

void Model::setCapturedImage(const ofPixels & pixels) {
	if (!pixels.isAllocated())
		return;

	captured_pixels = pixels;
	uploadCapturedTexture();
	variant = 5;
}

void Model::uploadCapturedTexture() {
	captured_texture = ofTexture();
	if (!captured_pixels.isAllocated())
		return;

	const bool was_arb = ofGetUsingArbTex();
	ofDisableArbTex();
	captured_texture.allocate(captured_pixels);
	captured_texture.enableMipmap();
	captured_texture.loadData(captured_pixels);
	captured_texture.setTextureWrap(GL_REPEAT, GL_REPEAT);
	if (was_arb)
		ofEnableArbTex();
	fabric_tint = ofFloatColor(1, 1, 1, 1);
	fabric_convolution = 0;
}

void Model::detachCaches() {
	// une copie (dupliquer) recoit ses propres maillages et sa propre texture :
	// sinon la copie et l'original partagent les memes donnees OpenGL
	// et modifier l'un modifie l'autre
	voxel_mesh = ofVboMesh();
	voxel_built = false;
	voxel_tint = ofFloatColor(1, 1, 1, 1);
	lowpoly_mesh = ofVboMesh();
	lowpoly_built = false;
	lowpoly_tint = ofFloatColor(1, 1, 1, 1);
	rim_mesh = ofVboMesh();
	fabric_mesh = ofVboMesh();
	fabric_built = false;
	uploadCapturedTexture();
}

void Model::buildFabric() const {
	fabric_mesh.clear();
	fabric_mesh.setMode(OF_PRIMITIVE_TRIANGLES);
	fabric_built = true;

	std::vector<glm::vec3> triangles = collectTriangles();
	if (triangles.size() < 3)
		return;

	glm::vec3 min = triangles[0];
	glm::vec3 max = triangles[0];
	for (const glm::vec3 & p : triangles) {
		min = glm::min(min, p);
		max = glm::max(max, p);
	}

	const glm::vec3 extent = max - min;
	const float tile = std::max({ extent.x, extent.y, extent.z }) / 4.0f;
	if (tile <= 0)
		return;

	for (size_t t = 0; t + 2 < triangles.size(); t += 3) {
		const glm::vec3 & A = triangles[t];
		const glm::vec3 & B = triangles[t + 1];
		const glm::vec3 & C = triangles[t + 2];

		glm::vec3 normal = glm::cross(B - A, C - A);
		const float length = glm::length(normal);
		if (length <= 0)
			continue;
		normal /= length;

		const glm::vec3 n = glm::abs(normal);

		for (const glm::vec3 & p : { A, B, C }) {
			const glm::vec3 q = (p - min) / tile;
			glm::vec2 uv;
			if (n.x >= n.y && n.x >= n.z)
				uv = glm::vec2(q.z, -q.y); 
			else if (n.y >= n.z)
				uv = glm::vec2(q.x, q.z);
			else
				uv = glm::vec2(q.x, -q.y); 

			fabric_mesh.addVertex(p);
			fabric_mesh.addNormal(normal);
			fabric_mesh.addTexCoord(uv);
		}
	}
}

void Model::applyFabricTint(const ofFloatColor & tint) const {
	if ((tint == fabric_tint && convolution == fabric_convolution) || !captured_pixels.isAllocated())
		return;
	fabric_tint = tint;
	fabric_convolution = convolution;

	ofPixels tinted = applyConvolution(captured_pixels, convolution);
	for (size_t y = 0; y < tinted.getHeight(); y++) {
		for (size_t x = 0; x < tinted.getWidth(); x++) {
			ofColor c = tinted.getColor(x, y);
			c.r = static_cast<unsigned char>(c.r * tint.r);
			c.g = static_cast<unsigned char>(c.g * tint.g);
			c.b = static_cast<unsigned char>(c.b * tint.b);
			tinted.setColor(x, y, c);
		}
	}
	captured_texture.loadData(tinted);
}

void Model::updateRim() const {
	if (!camera)
		return;

	const glm::mat4 to_world = getGlobalTransformMatrix() * getLocalMatrix();
	const glm::vec3 eye = glm::vec3(glm::inverse(to_world) * glm::vec4(camera->getGlobalPosition(), 1.0f));

	const float f0 = 0.04f; 
	const std::vector<glm::vec3> & vertices = rim_mesh.getVertices();
	const std::vector<glm::vec3> & normals = rim_mesh.getNormals();
	std::vector<ofFloatColor> & colors = rim_mesh.getColors();

	for (size_t k = 0; k + 2 < vertices.size(); k += 3) {
		const glm::vec3 center = (vertices[k] + vertices[k + 1] + vertices[k + 2]) / 3.0f;
		const glm::vec3 v = glm::normalize(eye - center);
		const float d = std::abs(glm::dot(normals[k], v));
		const float f = f0 + (1.0f - f0) * std::pow(1.0f - d, 5.0f);
		for (int j = 0; j < 3; j++)
			colors[k + j] = ofFloatColor(f, f, f, 1.0f);
	}
}

void Model::getWorldBounds(glm::vec3 & min, glm::vec3 & max) const {
	// boite alignee sur les axes du monde : les 8 coins de la boite locale
	// passes dans le repere du monde, puis min / max composante par composante
	glm::vec3 local_min;
	glm::vec3 local_max;
	getLocalBounds(local_min, local_max);
	const glm::mat4 to_world = getGlobalTransformMatrix() * getLocalMatrix();

	min = glm::vec3(std::numeric_limits<float>::max());
	max = glm::vec3(std::numeric_limits<float>::lowest());
	for (int i = 0; i < 8; i++) {
		const glm::vec3 corner(
			(i & 1) ? local_max.x : local_min.x,
			(i & 2) ? local_max.y : local_min.y,
			(i & 4) ? local_max.z : local_min.z);
		const glm::vec3 world = glm::vec3(to_world * glm::vec4(corner, 1.0f));
		min = glm::min(min, world);
		max = glm::max(max, world);
	}
}

void Model::drawBoundingBox() const {
	glm::vec3 min;
	glm::vec3 max;
	getLocalBounds(min, max);
	ofPushStyle();   // le style (remplissage, epaisseur, couleur) ne doit pas deborder sur les dessins suivants
	ofPushMatrix();
	ofMultMatrix(getGlobalTransformMatrix() * getLocalMatrix());
	ofNoFill();
	ofSetLineWidth(2);
	ofSetColor(0, 170, 255);
	ofDrawBox((min + max) * 0.5f, max.x - min.x, max.y - min.y, max.z - min.z);
	ofPopMatrix();
	ofPopStyle();
}
