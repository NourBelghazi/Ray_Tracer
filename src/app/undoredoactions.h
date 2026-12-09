// Actions annulables de l'historique (undo / redo) :
// - TransformAction : transformation et attributs des elements
// - SettingsAction  : reglages globaux (fond, contour)
// - DeleteAction : suppression d'elements
// - GroupAction / UngroupAction : grouper / degrouper
// - OrderAction     : ordre d'affichage
// - AddAction       : import / coller

#pragma once

#include "ofMain.h"
#include "app/action.h"
#include "scene/sceneobject.h"
#include "ui/interface.h"
#include "scene/scene.h"
#include "color/palette.h"
#include <vector>

struct TransformState
{
	glm::vec3 position;
	glm::quat orientation;
	glm::vec3 scale;
	float rotation_z;
	ofColor fill_color;
	bool visible;
	bool behind_3d;
	int variant = -1;      // modeles 3D seulement (-1 = pas un modele)
	int color_mode = -1;
	float opacity = 1.0f;
	int finish = -1;
	int material_preset = -1;
	int texture_filter = -1;
	int convolution = -1;
	ofColor stroke_color;
	float stroke_width = -1.0f;
	glm::vec2 shape_size = glm::vec2(0.0f);
	int plane_texture = -1;
	float plane_tile = 0.0f;
	glm::vec2 plane_scroll = glm::vec2(0.0f);
	float plane_spin = 0.0f;
	int plane_wrap = -1;
	int plane_filter = -1;
	float plane_noise_detail = -1.0f;
	ofColor plane_noise_color;
	float plane_brick_scale = -1.0f;
	ofColor plane_brick_color;
	int curve_type = -1;
	int curve_resolution = -1;
	std::vector<glm::vec3> curve_points;
	float curve_thickness = -1.0f;
	bool curve_show_points = true;
	std::vector<glm::vec3> surface_points;
	std::vector<glm::vec3> triangulation_points;
	std::string name;
};

class TransformAction : public Action 
{

public:
	TransformAction(std::vector<SceneObject *> elements,
		              std::vector<TransformState> before,
		              std::vector<TransformState> after);

  void undo() override;
	void redo() override;

  static TransformState capture(const SceneObject & element);
	static bool isSame(const TransformState & a, const TransformState & b);

private:
	void apply(const std::vector<TransformState> & states);

	std::vector<SceneObject *> elements;
	std::vector<TransformState> before;
	std::vector<TransformState> after;

};

struct SceneSettings {
	ofColor background;
	bool background_gradient = false;
	ofColor sky;
	ofColor stroke;
	float stroke_width;
	std::vector<ofColor> palette_colors;

	// reglages qui changent l'image de la scene (camera, profondeur de champ, filtre)
	float camera_fov = 60.0f;
	float camera_near = 1.0f;
	float camera_far = 5000.0f;
	bool camera_ortho = false;
	bool camera_grid = true;
	bool camera_floor = false;
	ofColor floor_color = ofColor(70, 74, 86, 120);
	bool dof_enabled = false;
	bool dof_follow_target = true;
	float dof_focus = 120.0f;
	float dof_range = 40.0f;
	float dof_blur = 8.0f;
	bool dof_show_focus = false;
	int scene_filter = 0;
	bool light_ambient = true;
	bool light_directional = true;
	bool light_point = true;
	bool light_spot = true;
	int shading_model = 3;
	int environment_map = 0;
	float environment_exposure = 1.0f;
	bool multi_lights = false;
	bool multi_lights_orbit = true;
	float multi_lights_radius = 110.0f;
	float multi_lights_height = 70.0f;
	float multi_lights_attenuation = 0.004f;
	int multi_light_index = 1;
	ofColor multi_light_color;
	bool deferred = false;
	int deferred_lights = 32;
	bool deferred_buffers = false;
	bool ray_shadows = true;
	float ray_light_size = 30.0f;
	float ray_light_angle = 59.0f;
	float glass_ior = 1.5f;
	float animate_duration = 4.0f;
};

class SettingsAction : public Action {
public:
	SettingsAction(Interface * gui, Palette * palette, SceneSettings before, SceneSettings after);
	void undo() override;
	void redo() override;

	static SceneSettings capture(Interface & gui, const Palette & palette);
	static bool isSame(const SceneSettings & a, const SceneSettings & b);

private:
	Interface * gui;
	Palette * palette;
	SceneSettings before;
	SceneSettings after;

	void apply(const SceneSettings & settings);
};

class DeleteAction : public Action {
public:
	explicit DeleteAction(std::vector<DeletedEntry> entries);

	void undo() override;
	void redo() override;

private:
	std::vector<DeletedEntry> entries;
};

class GroupAction : public Action {
public:
	GroupAction(SceneObject * group, std::vector<GroupedEntry> entries);

	void undo() override;
	void redo() override;

private:
	SceneObject * group;
	SceneObject * group_parent;
	int group_index = 0;
	std::unique_ptr<SceneObject> owned;
	std::vector<GroupedEntry> entries;
};

class UngroupAction : public Action {
public:
	explicit UngroupAction(std::vector<UngroupedEntry> entries);

	void undo() override;
	void redo() override;

private:
	std::vector<UngroupedEntry> entries;
};

class OrderAction : public Action {
public:
	explicit OrderAction(std::vector<MoveEntry> moves);

	void undo() override;
	void redo() override;

private:
	std::vector<MoveEntry> moves;
};

class AddAction : public Action {
public:
	explicit AddAction(SceneObject * object);

	void undo() override;
	void redo() override;

private:
	SceneObject * object;
	SceneObject * parent;
	int index = 0;
	std::unique_ptr<SceneObject> owned;
};
