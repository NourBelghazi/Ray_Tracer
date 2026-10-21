#pragma once

#include "ofMain.h"
#include "ofxGui.h"
#include "ui/colorcontrol.h"
#include "ui/toolbar.h"
#include "ui/statusbar.h"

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
  ofxGuiGroup object_group;
  ofxGuiGroup file_group;
  ofxGuiGroup drawing_group;
  ofxGuiGroup camera_group;
  ofxFloatSlider camera_fov;
  ofxFloatSlider camera_near;
  ofxFloatSlider camera_far;
  ofxToggle camera_ortho;
  ofxToggle camera_fly;
  ofxToggle camera_grid;
  ofxToggle camera_touchpad;
  ofxToggle camera_gizmo;
  ofxButton camera_reset_button;
  ofxLabel camera_active_name;
  ofxButton camera_next_button;
  ofxButton camera_add_button;
  ofxToggle camera_show_others;
  ofxGuiGroup dof_group;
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
  ofxButton finish_button;

  ToolBar toolbar;
  ofxFloatSlider stroke_width;

  ColorControl stroke_color;
  ColorControl fill_color;
  ColorControl background_color;

  void setup(const std::vector<Tool*>& tools);
  void update();
  ofRectangle getPanelShape() const;
  void draw(const StatusReport& report);
  bool contains(int x, int y) const;
  void setShowSaturation(bool show);
  void setShowTransform(bool show);

private:

  ofxPanel panel;
  ofxToggle hsb_mode;
  StatusBar status_bar;

  bool show_saturation = false;
  bool panel_needs_rebuild = true;
  bool show_transform = false;

  // accordeon : un seul groupe ouvert a la fois, pour que le panneau tienne dans la fenetre
  std::vector<ofxGuiGroup*> accordion_groups;
  std::vector<bool> accordion_was_open;

  void rebuildPanel();
  void onHsbModeChanged(bool & enabled);
  void onTranslateModeChanged(bool & enabled);
  void onRotateXModeChanged(bool & enabled);
  void onRotateYModeChanged(bool & enabled);
  void onRotateZModeChanged(bool & enabled);

};
