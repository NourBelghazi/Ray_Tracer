#pragma once

#include "scene/3d/element3d.h"
#include "ofxAssimpModelLoader.h"
#include <set>
#include <tuple>
#include <map>
#include <array>
#include <algorithm>

class Model : public Element3D {
public:
	friend class RayTracer;

	std::shared_ptr<ofxAssimpModelLoader> model = std::make_shared<ofxAssimpModelLoader>();
	static std::shared_ptr<ofShader> lighting_shader;
	ofCamera * camera = nullptr;
	int variant = 0;
	static const int variant_count = 6;
	static std::string getVariantName(int variant);
	int color_mode = 0;
	float opacity = 0.55f;
	int finish = 1;   // finition du materiau (2.2) : 0 mat, 1 satine, 2 brillant, 3 miroir (9.2), 4 verre (9.3)
	static const int finish_count = 5;
	int mirror_mesh = -1;
	static std::string getFinishName(int finish);
	static void applyFinish(ofMaterial & material, int finish);
	// materiaux (7.2) : 0 = aucun (couleur de remplissage + finition), puis 7 materiaux classiques
	int material_preset = 0;
	static const int material_count = 8;
	static std::string getMaterialName(int preset);
	static void applyMaterial(ofMaterial & material, int preset);
	static ofColor getMaterialColor(int preset);
	int texture_filter = 0;
	static const int texture_filter_count = 3;
	static std::string getTextureFilterName(int filter);
	int convolution = 0;
	static const int color_mode_count = 3;
	static std::string getColorModeName(int mode);
	void setCapturedImage(const ofPixels & pixels);
	void detachCaches();
	std::string getTypeName() const override;
	void customDraw(const ofBaseRenderer * renderer) const override;
	void drawSelection() const override;
	bool isInside(const ofRectangle& area) const override;
	std::unique_ptr<SceneObject> clone() const override;
	void drawForPicking() const override;
	void drawBoundingBox() const;
	void getWorldBounds(glm::vec3 & min, glm::vec3 & max) const;

protected:
	// points d'extension (4.2) : un modele importe passe par Assimp,
	// une primitive geometrique par son propre maillage ; les variantes marchent pour les deux
	virtual void drawOriginal() const;
	virtual void drawGeometry() const;
	virtual void drawGeometryWireframe() const;
	virtual glm::mat4 getLocalMatrix() const;
	virtual void getLocalBounds(glm::vec3 & min, glm::vec3 & max) const;
	virtual std::vector<glm::vec3> collectTriangles(std::vector<ofFloatColor> * colors = nullptr) const;
	std::vector<glm::vec3> collectMeshTriangles(unsigned int mesh_index) const;
	mutable ofMaterial material;
	void resetMaterial() const;

private:
	ofPixels captured_pixels;
	mutable ofTexture captured_texture;
	void drawVariant(bool picking) const;
	mutable ofVboMesh voxel_mesh;
	mutable bool voxel_built = false;
	mutable std::vector<ofFloatColor> voxel_colors;
	mutable ofFloatColor voxel_tint = ofFloatColor(1, 1, 1, 1);
	void buildVoxel() const;
	mutable ofVboMesh lowpoly_mesh;
	mutable bool lowpoly_built = false;
	void buildLowPoly() const;
	mutable std::vector<ofFloatColor> lowpoly_colors;
	mutable ofFloatColor lowpoly_tint = ofFloatColor(1, 1, 1, 1);
	void applyTint(ofVboMesh & mesh, const std::vector<ofFloatColor> & base, ofFloatColor & current, const ofFloatColor & tint) const;
	mutable ofVboMesh fabric_mesh;
	mutable bool fabric_built = false;
	void buildFabric() const;
	mutable ofFloatColor fabric_tint = ofFloatColor(1, 1, 1, 1);
	mutable int fabric_convolution = 0;
	void applyFabricTint(const ofFloatColor & tint) const;
	void uploadCapturedTexture();
	mutable ofVboMesh rim_mesh;
	void updateRim() const;
};
