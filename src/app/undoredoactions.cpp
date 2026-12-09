#include "app/undoredoactions.h"
#include "scene/3d/model.h"
#include "scene/3d/texturedplane.h"
#include "scene/3d/parametriccurve.h"
#include "scene/3d/beziersurface.h"
#include "scene/3d/triangulation.h"
#include "scene/2d/vectorshape.h"
#include "scene/2d/image.h"


TransformAction::TransformAction(std::vector<SceneObject *> elements,
		                             std::vector<TransformState> before,
		                             std::vector<TransformState> after)
	: elements(std::move(elements))
	, before(std::move(before))
	, after(std::move(after)) {}

	void TransformAction::undo() { apply(before); }
  void TransformAction::redo() { apply(after); }

  TransformState TransformAction::capture(const SceneObject & element)
  {
		TransformState state;
	  state.position = element.getPosition();
		state.orientation = element.getOrientationQuat();
	  state.scale = element.getScale();
		state.rotation_z = element.rotation_z;
		state.fill_color = element.getFillColor();
		state.visible = element.visible;
		state.behind_3d = element.behind_3d;
		// modeles 3D et primitives : variante, mode de couleur, opacite, finition
		if (const Model * model = dynamic_cast<const Model *>(&element)) {
			state.variant = model->variant;
			state.color_mode = model->color_mode;
			state.opacity = model->opacity;
			state.finish = model->finish;
			state.material_preset = model->material_preset;
			state.texture_filter = model->texture_filter;
			state.convolution = model->convolution;
		}
		if (const Image * image = dynamic_cast<const Image *>(&element))
			state.convolution = image->convolution;
		if (const VectorShape * shape = dynamic_cast<const VectorShape *>(&element)) {
			state.stroke_color = shape->stroke_color;
			state.stroke_width = shape->stroke_width;
			state.shape_size = shape->size;
		}
		if (const TexturedPlane * plane = dynamic_cast<const TexturedPlane *>(&element)) {
			state.plane_texture = plane->texture_index;
			state.plane_tile = plane->tile;
			state.plane_scroll = plane->scroll;
			state.plane_spin = plane->spin;
			state.plane_wrap = plane->wrap;
			state.plane_filter = plane->filter;
			state.plane_noise_detail = plane->noise_detail;
			state.plane_noise_color = plane->noise_color;
			state.plane_brick_scale = plane->brick_scale;
			state.plane_brick_color = plane->brick_color;
		}
		if (const ParametricCurve * curve = dynamic_cast<const ParametricCurve *>(&element)) {
			state.curve_type = curve->type;
			state.curve_resolution = curve->resolution;
			state.curve_points = curve->points;
			state.curve_thickness = curve->thickness;
			state.curve_show_points = curve->show_points;
		}
		if (const BezierSurface * surface = dynamic_cast<const BezierSurface *>(&element))
			state.surface_points = surface->points;
		if (const Triangulation * triangulation = dynamic_cast<const Triangulation *>(&element))
			state.triangulation_points = triangulation->points;
		state.name = element.name;
		return state;
	}

  bool TransformAction::isSame(const TransformState & a, const TransformState & b)
  {
	  return a.position == b.position && 
           a.orientation == b.orientation && 
           a.scale == b.scale && 
           a.rotation_z == b.rotation_z &&
            a.fill_color == b.fill_color &&
            a.visible == b.visible &&
            a.behind_3d == b.behind_3d &&
            a.variant == b.variant &&
            a.color_mode == b.color_mode &&
            a.opacity == b.opacity &&
            a.finish == b.finish &&
            a.material_preset == b.material_preset &&
            a.texture_filter == b.texture_filter &&
            a.convolution == b.convolution &&
            a.stroke_color == b.stroke_color &&
            a.stroke_width == b.stroke_width &&
            a.shape_size == b.shape_size &&
            a.plane_texture == b.plane_texture &&
            a.plane_tile == b.plane_tile &&
            a.plane_scroll == b.plane_scroll &&
            a.plane_spin == b.plane_spin &&
            a.plane_wrap == b.plane_wrap &&
            a.plane_filter == b.plane_filter &&
            a.plane_noise_detail == b.plane_noise_detail &&
            a.plane_noise_color == b.plane_noise_color &&
            a.plane_brick_scale == b.plane_brick_scale &&
            a.plane_brick_color == b.plane_brick_color &&
            a.curve_type == b.curve_type &&
            a.curve_resolution == b.curve_resolution &&
            a.curve_points == b.curve_points &&
            a.curve_thickness == b.curve_thickness &&
            a.curve_show_points == b.curve_show_points &&
            a.surface_points == b.surface_points &&
            a.triangulation_points == b.triangulation_points &&
            a.name == b.name;
  }

  void TransformAction::apply(const std::vector<TransformState> & states) 
  {
	  if (states.size() != elements.size())
		  return;

	  for (size_t i = 0; i < elements.size(); i++) {
      SceneObject * element = elements[i];
		  const TransformState & state = states[i];

      element->setPosition(state.position);
		  element->setOrientation(state.orientation);
		  element->setScale(state.scale);
	    element->rotation_z = state.rotation_z;
		  element->setFillColor(state.fill_color);
		  element->visible = state.visible;
		  element->behind_3d = state.behind_3d;
		  if (Model * model = dynamic_cast<Model *>(element)) {
			  model->variant = state.variant;
			  model->color_mode = state.color_mode;
			  model->opacity = state.opacity;
			  model->finish = state.finish;
			  model->material_preset = state.material_preset;
			  model->texture_filter = state.texture_filter;
			  model->convolution = state.convolution;
		  }
		  if (Image * image = dynamic_cast<Image *>(element))
			  image->setConvolution(state.convolution);
		  if (VectorShape * shape = dynamic_cast<VectorShape *>(element)) {
			  shape->stroke_color = state.stroke_color;
			  shape->stroke_width = state.stroke_width;
			  shape->size = state.shape_size;
		  }
		  if (TexturedPlane * plane = dynamic_cast<TexturedPlane *>(element)) {
			  plane->texture_index = state.plane_texture;
			  plane->tile = state.plane_tile;
			  plane->scroll = state.plane_scroll;
			  plane->spin = state.plane_spin;
			  plane->wrap = state.plane_wrap;
			  plane->filter = state.plane_filter;
			  plane->noise_detail = state.plane_noise_detail;
			  plane->noise_color = state.plane_noise_color;
			  plane->brick_scale = state.plane_brick_scale;
			  plane->brick_color = state.plane_brick_color;
			  plane->rebuildProcedural();
		  }
		  if (ParametricCurve * curve = dynamic_cast<ParametricCurve *>(element)) {
			  curve->type = state.curve_type;
			  curve->resolution = state.curve_resolution;
			  curve->points = state.curve_points;
			  curve->thickness = state.curve_thickness;
			  curve->show_points = state.curve_show_points;
		  }
		  if (BezierSurface * surface = dynamic_cast<BezierSurface *>(element))
			  surface->points = state.surface_points;
		  if (Triangulation * triangulation = dynamic_cast<Triangulation *>(element))
			  if (triangulation->points != state.triangulation_points)
				  triangulation->setPoints(state.triangulation_points);
		  element->name = state.name;
	  }
  }
  
  SettingsAction::SettingsAction(Interface * gui, Palette * palette, SceneSettings before, SceneSettings after)
	  : gui(gui)
	  , palette(palette)
	  , before(before)
	  , after(after) { }

  void SettingsAction::undo() { apply(before); }
  void SettingsAction::redo() { apply(after); }

  SceneSettings SettingsAction::capture(Interface & gui, const Palette & palette) {
	  SceneSettings settings;
	  settings.background = gui.background_color.get();
	  settings.background_gradient = gui.background_gradient;
	  settings.sky = gui.sky_color.get();
	  settings.stroke = gui.stroke_color.get();
	  settings.stroke_width = gui.stroke_width;
	  for (size_t i = 0; i < palette.size(); i++)
		  settings.palette_colors.push_back(palette.at(i));

	  settings.camera_fov = gui.camera_fov;
	  settings.camera_near = gui.camera_near;
	  settings.camera_far = gui.camera_far;
	  settings.camera_ortho = gui.camera_ortho;
	  settings.camera_grid = gui.camera_grid;
	  settings.camera_floor = gui.camera_floor;
	  settings.floor_color = gui.floor_color;
	  settings.dof_enabled = gui.dof_enabled;
	  settings.dof_follow_target = gui.dof_follow_target;
	  settings.dof_focus = gui.dof_focus;
	  settings.dof_range = gui.dof_range;
	  settings.dof_blur = gui.dof_blur;
	  settings.dof_show_focus = gui.dof_show_focus;
	  settings.scene_filter = gui.scene_filter;
	  settings.light_ambient = gui.light_ambient;
	  settings.light_directional = gui.light_directional;
	  settings.light_point = gui.light_point;
	  settings.light_spot = gui.light_spot;
	  settings.shading_model = gui.getShadingModel();
	  settings.environment_map = gui.environment_map;
	  settings.environment_exposure = gui.environment_exposure;
	  settings.multi_lights = gui.multi_lights;
	  settings.multi_lights_orbit = gui.multi_lights_orbit;
	  settings.multi_lights_radius = gui.multi_lights_radius;
	  settings.multi_lights_height = gui.multi_lights_height;
	  settings.multi_lights_attenuation = gui.multi_lights_attenuation;
	  settings.multi_light_index = gui.multi_light_index;
	  settings.multi_light_color = gui.multi_light_color;
	  settings.deferred = gui.deferred;
	  settings.deferred_lights = gui.deferred_lights;
	  settings.deferred_buffers = gui.deferred_buffers;
	  settings.ray_shadows = gui.ray_shadows;
	  settings.ray_light_size = gui.ray_light_size;
	  settings.ray_light_angle = gui.ray_light_angle;
	  settings.glass_ior = gui.glass_ior;
	  settings.animate_duration = gui.animate_duration;
	  return settings;
  }

  bool SettingsAction::isSame(const SceneSettings & a, const SceneSettings & b) {
	  return a.background == b.background
		  && a.background_gradient == b.background_gradient
		  && a.sky == b.sky
		  && a.stroke == b.stroke
		  && a.stroke_width == b.stroke_width
		  && a.palette_colors == b.palette_colors
		  && a.camera_fov == b.camera_fov
		  && a.camera_near == b.camera_near
		  && a.camera_far == b.camera_far
		  && a.camera_ortho == b.camera_ortho
		  && a.camera_grid == b.camera_grid
		  && a.camera_floor == b.camera_floor
		  && a.floor_color == b.floor_color
		  && a.dof_enabled == b.dof_enabled
		  && a.dof_follow_target == b.dof_follow_target
		  && a.dof_focus == b.dof_focus
		  && a.dof_range == b.dof_range
		  && a.dof_blur == b.dof_blur
		  && a.dof_show_focus == b.dof_show_focus
		  && a.scene_filter == b.scene_filter
		  && a.light_ambient == b.light_ambient
		  && a.light_directional == b.light_directional
		  && a.light_point == b.light_point
		  && a.light_spot == b.light_spot
		  && a.shading_model == b.shading_model
		  && a.environment_map == b.environment_map
		  && a.environment_exposure == b.environment_exposure
		  && a.multi_lights == b.multi_lights
		  && a.multi_lights_orbit == b.multi_lights_orbit
		  && a.multi_lights_radius == b.multi_lights_radius
		  && a.multi_lights_height == b.multi_lights_height
		  && a.multi_lights_attenuation == b.multi_lights_attenuation
		  && a.multi_light_index == b.multi_light_index
		  && a.multi_light_color == b.multi_light_color
		  && a.deferred == b.deferred
		  && a.deferred_lights == b.deferred_lights
		  && a.deferred_buffers == b.deferred_buffers
		  && a.ray_shadows == b.ray_shadows
		  && a.ray_light_size == b.ray_light_size
		  && a.ray_light_angle == b.ray_light_angle
		  && a.glass_ior == b.glass_ior
		  && a.animate_duration == b.animate_duration;
  }

  void SettingsAction::apply(const SceneSettings & settings) {
	  gui->background_color.set(settings.background);
	  gui->background_gradient = settings.background_gradient;
	  gui->sky_color.set(settings.sky);
	  gui->stroke_color.set(settings.stroke);
	  gui->stroke_width = settings.stroke_width;
	  palette->replaceWith(settings.palette_colors);

	  gui->camera_fov = settings.camera_fov;
	  gui->camera_near = settings.camera_near;
	  gui->camera_far = settings.camera_far;
	  gui->camera_ortho = settings.camera_ortho;
	  gui->camera_grid = settings.camera_grid;
	  gui->camera_floor = settings.camera_floor;
	  gui->floor_color = settings.floor_color;
	  gui->dof_enabled = settings.dof_enabled;
	  gui->dof_follow_target = settings.dof_follow_target;
	  gui->dof_focus = settings.dof_focus;
	  gui->dof_range = settings.dof_range;
	  gui->dof_blur = settings.dof_blur;
	  gui->dof_show_focus = settings.dof_show_focus;
	  gui->scene_filter = settings.scene_filter;
	  gui->light_ambient = settings.light_ambient;
	  gui->light_directional = settings.light_directional;
	  gui->light_point = settings.light_point;
	  gui->light_spot = settings.light_spot;
	  gui->setShadingModel(settings.shading_model);
	  gui->environment_map = settings.environment_map;
	  gui->environment_exposure = settings.environment_exposure;
	  gui->multi_lights = settings.multi_lights;
	  gui->multi_lights_orbit = settings.multi_lights_orbit;
	  gui->multi_lights_radius = settings.multi_lights_radius;
	  gui->multi_lights_height = settings.multi_lights_height;
	  gui->multi_lights_attenuation = settings.multi_lights_attenuation;
	  gui->multi_light_index = settings.multi_light_index;
	  gui->multi_light_color = settings.multi_light_color;
	  gui->deferred = settings.deferred;
	  gui->deferred_lights = settings.deferred_lights;
	  gui->deferred_buffers = settings.deferred_buffers;
	  gui->ray_shadows = settings.ray_shadows;
	  gui->ray_light_size = settings.ray_light_size;
	  gui->ray_light_angle = settings.ray_light_angle;
	  gui->glass_ior = settings.glass_ior;
	  gui->animate_duration = settings.animate_duration;
  }

  
  DeleteAction::DeleteAction(std::vector<DeletedEntry> entries)
	  : entries(std::move(entries)) { }

  void DeleteAction::undo() {
	  for (auto it = entries.rbegin(); it != entries.rend(); ++it)
		  if (it->owned)
			  it->parent->insertChild(std::move(it->owned), it->index);
  }

  void DeleteAction::redo() {
	  for (DeletedEntry & entry : entries)
		  entry.owned = entry.parent->detachChild(entry.object);
  }

  GroupAction::GroupAction(SceneObject * group, std::vector<GroupedEntry> entries)
	  : group(group)
	  , group_parent(group->getParentObject())
	  , entries(std::move(entries)) { }

  void GroupAction::undo() {
	  for (auto it = entries.rbegin(); it != entries.rend(); ++it)
		  it->old_parent->insertChild(group->detachChild(it->object), it->old_index);

	  group_index = group_parent->indexOfChild(group);
	  owned = group_parent->detachChild(group);
  }

  void GroupAction::redo() {
	  group_parent->insertChild(std::move(owned), group_index);
	  for (GroupedEntry & entry : entries)
		  group->addChild(entry.old_parent->detachChild(entry.object));
  }

  UngroupAction::UngroupAction(std::vector<UngroupedEntry> entries)
	  : entries(std::move(entries)) { }

  void UngroupAction::undo() {
	  for (auto it = entries.rbegin(); it != entries.rend(); ++it) {
		  it->parent->insertChild(std::move(it->owned), it->group_index);
		  for (SceneObject * child : it->children)
			  it->group->addChild(it->parent->detachChild(child));
	  }
  }

  void UngroupAction::redo() {
	  for (UngroupedEntry & entry : entries) {
		  for (SceneObject * child : entry.children)
			  entry.parent->addChild(entry.group->detachChild(child));
		  entry.owned = entry.parent->detachChild(entry.group);
	  }
  }

  OrderAction::OrderAction(std::vector<MoveEntry> moves)
	  : moves(std::move(moves)) { }

  void OrderAction::undo() {
	  for (auto it = moves.rbegin(); it != moves.rend(); ++it)
		  it->parent->moveChildTo(it->object, it->from);
  }

  void OrderAction::redo() {
	  for (MoveEntry & move : moves)
		  move.parent->moveChildTo(move.object, move.to);
  }

  AddAction::AddAction(SceneObject * object)
	  : object(object)
	  , parent(object->getParentObject()) { }

  void AddAction::undo() {
	  index = parent->indexOfChild(object);
	  owned = parent->detachChild(object);
  }

  void AddAction::redo() {
	  parent->insertChild(std::move(owned), index);
  }
