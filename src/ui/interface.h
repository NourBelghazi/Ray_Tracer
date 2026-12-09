#pragma once

#include "ofMain.h"
#include "ofxGui.h"
#include "ui/colorcontrol.h"
#include "ui/toolbar.h"
#include "ui/statusbar.h"
#include "ui/rail.h"
#include "ui/helppanel.h"

class Interface
{
public:

  ofxFloatSlider saturation;
  ofxFloatSlider scale;
  ofxToggle translate_mode;
  ofxToggle rotate_x_mode;
  ofxToggle rotate_y_mode;
  ofxToggle rotate_z_mode;
  ofxButton import_image_button;
  ofxButton import_model_button;
  ofxButton undo_button;
  ofxButton redo_button;
  ofxFloatSlider camera_fov;
  ofxFloatSlider camera_near;
  ofxFloatSlider camera_far;
  ofxToggle camera_ortho;
  ofxToggle camera_fly;
  ofxToggle camera_grid;
  ofxToggle camera_floor;
  ofxColorSlider floor_color;   // couleur et transparence (alpha) du sol
  ofxToggle camera_touchpad;
  ofxToggle camera_gizmo;
  ofxButton camera_reset_button;
  ofxButton camera_focus_button;
  ofxLabel camera_active_name;
  ofxButton camera_next_button;
  ofxButton camera_add_button;
  ofxToggle camera_show_others;
  ofxToggle dof_enabled;
  ofxToggle dof_follow_target;
  ofxFloatSlider dof_focus;
  ofxFloatSlider dof_range;
  ofxFloatSlider dof_blur;
  ofxToggle dof_show_focus;
  ofxButton dof_focus_selection;
  ofxIntSlider scene_filter;
  ofxButton record_button;
  ofxFloatSlider record_duration;
  ofxIntSlider record_frame_rate;
  ofxButton delete_button;
  ofxButton move_up_button;
  ofxButton move_down_button;
  ofxButton rename_button;
  ofxButton duplicate_button;
  ofxButton variant_button;
  ofxButton color_mode_button;
  ofxButton texture_filter_button;
  ofxButton convolution_button;
  ofxButton finish_button;
  ofxButton material_button;   // materiaux (7.2)
  ofxButton group_button;
  ofxButton ungroup_button;
  ofxButton capture_button;
  ofxButton view_front_button;
  ofxButton view_side_button;
  ofxButton view_top_button;
  ofxButton next_shape_button;
  ofxButton add_textured_plane_button;
  ofxButton add_curve_button;
  ofxButton animate_curve_button;   // courbe d'animation (8.5)
  ofxFloatSlider animate_duration;
  ofxButton add_bezier_surface_button;
  ofxButton add_triangulation_button;   // triangulation de Delaunay (8.1)
  ofxButton new_points_button;
  ofxButton add_mirror_button;
  ofxButton ray_trace_button;
  ofxToggle ray_shadows;              // ombrage (9.4)
  ofxFloatSlider ray_light_size;
  ofxFloatSlider ray_light_angle;
  ofxFloatSlider glass_ior;   // indice de refraction du verre (9.3)
  ofxButton ray_march_button;
  ofxButton histogram_button;
  ofxToggle light_ambient;
  ofxToggle light_directional;
  ofxToggle light_point;
  ofxToggle light_spot;
  // lumieres multiples (7.4)
  ofxToggle multi_lights;
  ofxToggle multi_lights_orbit;
  ofxFloatSlider multi_lights_radius;
  ofxFloatSlider multi_lights_height;
  ofxFloatSlider multi_lights_attenuation;
  ofxIntSlider multi_light_index;
  ofxColorSlider multi_light_color;
  ofxToggle shading_lambert;
  ofxToggle shading_gouraud;
  ofxToggle shading_phong;
  ofxToggle shading_blinn_phong;
  ofxToggle deferred;                 // rendu en differe (10.2)
  ofxIntSlider deferred_lights;
  ofxToggle deferred_buffers;
  ofxToggle shading_toon;    // rendu non realiste (7.5) : ombrage en aplats
  ofxToggle shading_gooch;   // rendu non realiste (7.5) : tons chauds et froids
  ofxIntSlider environment_map;
  ofxLabel environment_name;
  ofxFloatSlider environment_exposure;
  ofxLabel filter_name;

  ofxToggle show_bounding_box;

  ToolBar toolbar;
  ofxFloatSlider stroke_width;

  ColorControl stroke_color;
  ColorControl fill_color;
  ColorControl background_color;
  ofxToggle background_gradient;   // fond en degrade : ciel en haut, couleur de fond a l'horizon
  ColorControl sky_color;
  ofxLabel vector_type_name;
  ofxButton vector_next_button;
  ofxButton sky_preset_button;     // ambiance suivante : jour, coucher de soleil, soiree, nuit

  void setup(const std::vector<Tool*>& tools);
  void update();
  ofRectangle getPanelShape() const;
  void draw(const StatusReport& report);
  bool contains(int x, int y) const;
  bool mousePressed(int x, int y, int button);
  void setShowSaturation(bool show);
  void setShowTransform(bool show);
  void setVectorTypeName(const std::string& name);
  void showMessage(const std::string& text, bool warning = false);
  int getShadingModel() const;
  void setShadingModel(int model);

private:

  // barre de gauche : survoler une section ouvre son panneau, cliquer l'epingle
  enum Section { Tools, Edit, Files, Drawing, Create, Appearance, Camera, Lights, Render, SectionCount };
  struct Block
  {
    std::string title;
    std::vector<ofxBaseGui*> controls;
  };
  Rail rail;
  HelpPanel help_panel;
  ofxGuiGroup flyout;
  std::array<ofxGuiGroup, 6> blocks;   // sous-titres du panneau ouvert
  std::vector<std::string> section_names;
  std::vector<std::vector<Block>> section_blocks;
  int open_item = -1;
  bool pinned = false;
  float leave_time = -1.0f;
  const float close_delay = 0.35f;   // s, pour traverser l'espace entre la barre et le panneau
  ofxButton color_space_button;
  bool hsb_mode = false;
  StatusBar status_bar;

  bool show_saturation = false;
  bool panel_needs_rebuild = true;
  bool show_transform = false;

  void layout();
  void updateFlyout();
  void open(int item);
  void close();
  void rebuildFlyout();
  ofRectangle getOpenShape() const;
  void onColorSpaceClicked();
  void onBackgroundGradientChanged(bool& enabled);
  int shading_selected = 3;
  void onShadingLambertChanged(bool & enabled);
  void onShadingGouraudChanged(bool & enabled);
  void onShadingPhongChanged(bool & enabled);
  void onShadingBlinnPhongChanged(bool & enabled);
  void onShadingToonChanged(bool & enabled);
  void onShadingGoochChanged(bool & enabled);
  void selectShading(int model);
  void onTranslateModeChanged(bool & enabled);
  void onRotateXModeChanged(bool & enabled);
  void onRotateYModeChanged(bool & enabled);
  void onRotateZModeChanged(bool & enabled);

};
