#include "ui/interface.h"
#include "ui/style.h"

using style::label;

void Interface::setup(const std::vector<Tool*>& tools)
{
  toolbar.setup(tools);

  // ---- options des outils (affichees selon l'outil actif, dans la section Outils)
  saturation.setup(label("Saturation du découpage (S + molette)"), 1.0f, 0.0f, 2.0f);
  translate_mode.setup(label("Flèches de translation (T)"), false);
  rotate_x_mode.setup(label("Rotation X (X)"), false);
  rotate_y_mode.setup(label("Rotation Y (Y)"), false);
  rotate_z_mode.setup(label("Rotation Z (Z)"), false);
  scale.setup(label("Échelle (S + glisser)"), 1.0f, 0.05f, 5.0f);

  // ---- Édition
  undo_button.setup(label("Annuler (Ctrl+Z)"));
  redo_button.setup(label("Rétablir (Ctrl+Y)"));
  delete_button.setup(label("Supprimer (Suppr)"));
  duplicate_button.setup(label("Dupliquer (Ctrl+D)"));
  rename_button.setup(label("Renommer (N)"));
  move_up_button.setup(label("Avancer (Haut)"));
  move_down_button.setup(label("Reculer (Bas)"));
  group_button.setup(label("Grouper la sélection (G)"));
  ungroup_button.setup(label("Dégrouper (U)"));

  // ---- Fichiers
  import_image_button.setup(label("Importer une image (I)"));
  import_model_button.setup(label("Importer un modèle 3D (M)"));
  capture_button.setup(label("Capture d'écran (Espace)"));
  record_button.setup(label("Enregistrer une séquence (R)"));
  record_duration.setup(label("Durée (s)"), 3.0f, 1.0f, 10.0f);
  record_frame_rate.setup(label("Images par seconde"), 15, 5, 30);

  // ---- Dessin (2.2) : le contenu depend du mode de couleur, voir rebuildFlyout
  color_space_button.setup(label("Couleurs : RGB"));
  stroke_width.setup(label("Épaisseur du contour"), 2.0f, 0.5f, 20.0f);
  stroke_color.setup(label("du contour"), ofColor::black);
  fill_color.setup(label("de remplissage"), ofColor::white);
  background_color.setup(label("de fond (horizon)"), ofColor(31));
  background_gradient.setup(label("Fond en dégradé"), false);
  sky_color.setup(label("du ciel"), ofColor(20, 25, 60));
  sky_preset_button.setup(label("Ambiance suivante"));
  vector_type_name.setup(label("Forme 2D"), label("Rectangle"));
  vector_next_button.setup(label("Forme 2D suivante (clic)"));

  // ---- Modèles 3D (4.4)
  variant_button.setup(label("Variante suivante (V)"));
  color_mode_button.setup(label("Mode de couleur suivant (C)"));
  texture_filter_button.setup(label("Filtrage de texture suivant"));
  convolution_button.setup(label("Convolution suivante"));
  // ---- Boîte de délimitation (4.1)
  show_bounding_box.setup(label("Boîte de délimitation (L)"), false);

  // ---- Formes 3D (4.2) : la finition ne concerne que les formes creees
  next_shape_button.setup(label("Forme suivante (clic)"));
  finish_button.setup(label("Finition suivante (F)"));
  material_button.setup(label("Matériau suivant"));
  add_textured_plane_button.setup(label("Plan texturé"));
  add_curve_button.setup(label("Ajouter une courbe"));
  animate_curve_button.setup(label("Animer sur la courbe"));
  animate_duration.setup(label("Durée d'un aller (s)"), 4.0f, 0.5f, 15.0f);
  add_bezier_surface_button.setup(label("Surface de Bézier"));
  add_triangulation_button.setup(label("Triangulation de Delaunay"));
  new_points_button.setup(label("Nouveaux points (triangulation)"));
  add_mirror_button.setup(label("Miroir (lancer de rayons)"));
  ray_trace_button.setup(label("Calculer l'image"));
  ray_shadows.setup(label("Ombres"), true);
  ray_light_size.setup(label("Ombres douces : taille de la lumière"), 30.0f, 0.0f, 100.0f);
  ray_light_angle.setup(label("Direction de la lumière (°)"), 59.0f, 0.0f, 360.0f);
  glass_ior.setup(label("Indice du verre"), 1.5f, 1.0f, 2.5f);
  ray_march_button.setup(label("Afficher le raymarching"));

  // ---- Caméra (5.1, 5.2)
  camera_active_name.setup(label("Caméra active"), label("Caméra 1"));
  camera_next_button.setup(label("Caméra suivante (K)"));
  camera_add_button.setup(label("Ajouter une caméra"));
  camera_show_others.setup(label("Afficher les caméras (O)"), false);
  view_front_button.setup(label("Vue de face (1)"));
  view_side_button.setup(label("Vue de côté (3)"));
  view_top_button.setup(label("Vue de dessus (7)"));
  camera_reset_button.setup(label("Réinitialiser la vue (0)"));
  camera_focus_button.setup(label("Cadrer la sélection (.)"));
  camera_fov.setup(label("Champ de vision"), 60.0f, 20.0f, 120.0f);
  camera_near.setup(label("Plan avant"), 1.0f, 0.1f, 500.0f);
  camera_far.setup(label("Plan arrière"), 5000.0f, 10.0f, 10000.0f);
  camera_ortho.setup(label("Projection orthogonale"), false);
  camera_fly.setup(label("Mode vol (Tab)"), false);
  camera_touchpad.setup(label("Pavé tactile (P)"), false);
  camera_grid.setup(label("Grille"), true);
  camera_floor.setup(label("Sol (J)"), false);
  floor_color.setup(label("Couleur du sol"), ofColor(70, 74, 86, 120), ofColor(0, 0, 0, 0), ofColor(255, 255, 255, 255));
  camera_gizmo.setup(label("Repère XYZ (A)"), true);

  // ---- Rendu (5.5, filtres, histogramme)
  dof_enabled.setup(label("Activer (D)"), false);
  dof_follow_target.setup(label("Mise au point sur le point visé"), true);
  dof_focus.setup(label("Distance nette"), 120.0f, 1.0f, 3000.0f);
  dof_range.setup(label("Plage nette"), 40.0f, 1.0f, 500.0f);
  dof_blur.setup(label("Flou maximal (px)"), 8.0f, 0.0f, 25.0f);
  dof_show_focus.setup(label("Afficher la mise au point"), false);
  dof_focus_selection.setup(label("Mise au point sur la sélection"));
  scene_filter.setup(label("Filtre"), 0, 0, 3);
  filter_name.setup(label("Filtre actif"), label("Aucun"));
  histogram_button.setup(label("Histogramme (H)"));
  light_ambient.setup(label("Lumière ambiante"), true);
  light_directional.setup(label("Lumière directionnelle"), true);
  light_point.setup(label("Lumière ponctuelle"), true);
  light_spot.setup(label("Projecteur"), true);
  multi_lights.setup(label("Activer (4 lumières)"), false);
  multi_lights_orbit.setup(label("Rotation"), true);
  multi_lights_radius.setup(label("Rayon"), 110.0f, 30.0f, 300.0f);
  multi_lights_height.setup(label("Hauteur"), 70.0f, 5.0f, 250.0f);
  multi_lights_attenuation.setup(label("Atténuation"), 0.004f, 0.0f, 0.03f);
  multi_light_index.setup(label("Lumière à régler"), 1, 1, 4);
  multi_light_color.setup(label("Couleur de la lumière"), ofColor(255, 60, 60), ofColor(0, 0), ofColor(255, 255));
  shading_lambert.setup(label("Lambert"), false);
  shading_gouraud.setup(label("Gouraud"), false);
  shading_phong.setup(label("Phong"), false);
  shading_blinn_phong.setup(label("Blinn-Phong"), true);
  deferred.setup(label("Activer"), false);
  deferred_lights.setup(label("Nombre de lumières"), 32, 0, 64);
  deferred_buffers.setup(label("Afficher le G-buffer"), false);
  shading_toon.setup(label("Cartoon"), false);
  shading_gooch.setup(label("Gooch"), false);
  environment_map.setup(label("Environnement"), 0, 0, 2);
  environment_name.setup(label("HDRI actif"), label("Aucun"));
  environment_exposure.setup(label("Exposition"), 1.0f, 0.1f, 4.0f);

  // ---- contenu de chaque section, en blocs avec un sous-titre (Outils et Dessin 2D sont construits dans rebuildFlyout)
  section_names = { label("Outils"), label("Édition"), label("Fichiers"), label("Dessin 2D"),
    label("Créer en 3D"), label("Apparence"), label("Caméra"), label("Lumières"), label("Rendu") };
  section_blocks.assign(SectionCount, {});
  section_blocks[Edit] = {
    { label("Historique"), { &undo_button, &redo_button } },
    { label("Sélection"), { &delete_button, &duplicate_button, &rename_button } },
    { label("Ordre et groupes"), { &move_up_button, &move_down_button, &group_button, &ungroup_button } } };
  section_blocks[Files] = {
    { label("Importer"), { &import_image_button, &import_model_button } },
    { label("Exporter"), { &capture_button, &record_button, &record_duration, &record_frame_rate } } };
  section_blocks[Create] = {
    { label("Formes"), { &next_shape_button, &add_textured_plane_button, &add_bezier_surface_button,
      &add_triangulation_button, &new_points_button, &add_mirror_button } },
    { label("Courbe"), { &add_curve_button, &animate_curve_button, &animate_duration } } };
  section_blocks[Appearance] = {
    { label("Modèle importé"), { &variant_button, &color_mode_button } },
    { label("Surface"), { &material_button, &finish_button, &glass_ior } },
    { label("Texture"), { &texture_filter_button, &convolution_button } },
    { label("Affichage"), { &show_bounding_box } } };
  section_blocks[Camera] = {
    { label("Caméras"), { &camera_active_name, &camera_next_button, &camera_add_button, &camera_show_others } },
    { label("Vues"), { &view_front_button, &view_side_button, &view_top_button, &camera_focus_button, &camera_reset_button } },
    { label("Projection"), { &camera_fov, &camera_near, &camera_far, &camera_ortho } },
    { label("Navigation"), { &camera_fly, &camera_touchpad } },
    { label("Affichage"), { &camera_grid, &camera_floor, &floor_color, &camera_gizmo } } };
  section_blocks[Lights] = {
    { label("Lumières de base"), { &light_ambient, &light_directional, &light_point, &light_spot } },
    { label("Lumières multiples"), { &multi_lights, &multi_lights_orbit, &multi_lights_radius, &multi_lights_height,
      &multi_lights_attenuation, &multi_light_index, &multi_light_color } },
    { label("Illumination"), { &shading_lambert, &shading_gouraud, &shading_phong, &shading_blinn_phong,
      &shading_toon, &shading_gooch } },
    { label("Environnement HDRI"), { &environment_map, &environment_name, &environment_exposure } } };
  section_blocks[Render] = {
    { label("Lancer de rayons"), { &ray_trace_button, &ray_shadows, &ray_light_size, &ray_light_angle } },
    { label("Raymarching"), { &ray_march_button } },
    { label("Rendu en différé"), { &deferred, &deferred_lights, &deferred_buffers } },
    { label("Profondeur de champ"), { &dof_enabled, &dof_follow_target, &dof_focus, &dof_range, &dof_blur,
      &dof_show_focus, &dof_focus_selection } },
    { label("Image"), { &scene_filter, &filter_name, &histogram_button } } };

  for (ofxGuiGroup& block : blocks) {
    block.setup("");
    block.unregisterMouseEvents();
  }

  rail.setup(section_names, label("Aide"));
  help_panel.setup();

  // un seul panneau volant, rempli avec la section ouverte ; ferme au depart
  flyout.setup(section_names[Tools]);
  flyout.unregisterMouseEvents();

  color_space_button.addListener(this, &Interface::onColorSpaceClicked);
  background_gradient.addListener(this, &Interface::onBackgroundGradientChanged);
  translate_mode.addListener(this, &Interface::onTranslateModeChanged);
  rotate_x_mode.addListener(this, &Interface::onRotateXModeChanged);
  rotate_y_mode.addListener(this, &Interface::onRotateYModeChanged);
  rotate_z_mode.addListener(this, &Interface::onRotateZModeChanged);
  shading_lambert.addListener(this, &Interface::onShadingLambertChanged);
  shading_gouraud.addListener(this, &Interface::onShadingGouraudChanged);
  shading_phong.addListener(this, &Interface::onShadingPhongChanged);
  shading_blinn_phong.addListener(this, &Interface::onShadingBlinnPhongChanged);
  shading_toon.addListener(this, &Interface::onShadingToonChanged);
  shading_gooch.addListener(this, &Interface::onShadingGoochChanged);
}

void Interface::update()
{
  // nom du filtre actif sous son curseur
  const std::string filter_names[] = { "Aucun", "Noir et blanc", "Sépia", "Inversion" };
  const int filter = static_cast<int>(ofClamp(static_cast<int>(scene_filter), 0, 3));
  const std::string wanted = label(filter_names[filter]);
  if (filter_name.getParameter().toString() != wanted)
    filter_name = wanted;

  if (!shading_lambert && !shading_gouraud && !shading_phong && !shading_blinn_phong && !shading_toon && !shading_gooch)
    setShadingModel(shading_selected);

  layout();
  updateFlyout();
}

void Interface::layout()
{
  // barre de gauche en haut ; l'Aide juste au-dessus du repere XYZ (ou en bas s'il est masque)
  const float bottom = status_bar.getShape().getTop() - style::margin;
  const float help_bottom = camera_gizmo ? bottom - style::gizmo_box - style::panel_gap : bottom;
  rail.place(glm::vec2(style::margin, style::margin), help_bottom);

  const float left = rail.getShape().getRight() + style::panel_gap;
  help_panel.place(glm::vec2(left, rail.getHelpShape().getBottom()));

  // panneau volant : a cote de l'entree ouverte, remonte s'il depasse en bas
  if (open_item >= 0 && open_item != rail.getHelpItem()) {
    float top = rail.getItemShape(open_item).getTop() - style::padding;
    const float height = flyout.getShape().getHeight();
    if (top + height > bottom)
      top = std::max(style::margin, bottom - height);
    flyout.setPosition(left, top);
  }
}

void Interface::updateFlyout()
{
  const int x = ofGetMouseX();
  const int y = ofGetMouseY();

  if (open_item == rail.getHelpItem())
    help_panel.update(x, y);

  // epingle : reste ouvert jusqu'au prochain clic
  if (pinned)
    return;

  // survol d'une entree : on ouvre sa section
  const int item = rail.itemAt(x, y);
  if (item >= 0) {
    if (item != open_item)
      open(item);
    leave_time = -1.0f;
    return;
  }

  // souris dans le panneau ouvert, ou bouton enfonce (curseur en cours de glissement) : on garde
  if (open_item < 0 || getOpenShape().inside(x, y) || ofGetMousePressed()) {
    leave_time = -1.0f;
    return;
  }

  // la souris est partie : on ferme apres un court delai
  const float now = ofGetElapsedTimef();
  if (leave_time < 0.0f)
    leave_time = now;
  else if (now - leave_time > close_delay)
    close();
}

bool Interface::mousePressed(int x, int y, int button)
{
  const int item = rail.itemAt(x, y);

  // clic sur une entree : epingler, ou desepingler si elle l'etait deja
  if (item >= 0 && button == OF_MOUSE_BUTTON_LEFT) {
    if (pinned && item == open_item) {
      pinned = false;
    } else {
      open(item);
      pinned = true;
    }
    return true;
  }

  // clic ailleurs que dans le panneau ouvert : il n'est plus epingle (il se fermera au depart de la souris)
  if (pinned && !(open_item >= 0 && getOpenShape().inside(x, y)))
    pinned = false;

  return rail.getShape().inside(x, y) || rail.getHelpShape().inside(x, y);
}

void Interface::open(int item)
{
  close();
  open_item = item;
  leave_time = -1.0f;

  if (item == rail.getHelpItem())
    return;

  rebuildFlyout();
  flyout.registerMouseEvents();
  layout();
}

void Interface::close()
{
  flyout.unregisterMouseEvents();
  open_item = -1;
  pinned = false;
}

void Interface::rebuildFlyout()
{
  flyout.clear();
  flyout.setName(section_names[open_item]);

  if (open_item == Tools) {
    // outils, puis les options de l'outil actif juste en dessous
    toolbar.addTogglesTo(flyout);
    if (show_saturation)
      flyout.add(&saturation);
    if (show_transform) {
      flyout.add(&translate_mode);
      flyout.add(&rotate_x_mode);
      flyout.add(&rotate_y_mode);
      flyout.add(&rotate_z_mode);
      flyout.add(&scale);
    }
  } else if (open_item == Drawing) {
    // mode de couleur en premier, puis epaisseur et les 3 couleurs
    flyout.add(&vector_type_name);
    flyout.add(&vector_next_button);
    flyout.add(&color_space_button);
    flyout.add(&stroke_width);
    const ColorMode mode = hsb_mode ? ColorMode::Hsb : ColorMode::Rgb;
    stroke_color.addTo(flyout, mode);
    fill_color.addTo(flyout, mode);
    background_color.addTo(flyout, mode);
    // fond en degrade : la couleur du ciel n'apparait que si le degrade est actif
    flyout.add(&background_gradient);
    if (background_gradient)
      sky_color.addTo(flyout, mode);
    flyout.add(&sky_preset_button);
  } else {
    const std::vector<Block>& section = section_blocks[open_item];
    for (std::size_t i = 0; i < section.size() && i < blocks.size(); i++) {
      blocks[i].clear();
      blocks[i].setName(section[i].title);
      if (blocks[i].isMinimized())
        blocks[i].maximize();
      for (ofxBaseGui* control : section[i].controls)
        blocks[i].add(control);
      flyout.add(&blocks[i]);
    }
  }

  // memes couleurs pour tous : les controles membres ont ete construits avant le theme
  // (aussi dans les sous-groupes, ex. les 4 curseurs d'une couleur)
  std::function<void(ofxGuiGroup&)> theme = [&theme](ofxGuiGroup& group) {
    style::applyTheme(group);
    for (std::size_t i = 0; i < group.getNumControls(); i++) {
      ofxBaseGui* control = group.getControl(i);
      style::applyTheme(*control);
      if (ofxGuiGroup* child = dynamic_cast<ofxGuiGroup*>(control))
        theme(*child);
    }
  };
  theme(flyout);

  panel_needs_rebuild = false;
}

ofRectangle Interface::getOpenShape() const
{
  if (open_item < 0)
    return ofRectangle();

  const ofRectangle panel = open_item == rail.getHelpItem() ? help_panel.getShape() : flyout.getShape();

  // on inclut l'espace entre la barre et le panneau, pour pouvoir le traverser
  ofRectangle shape = panel;
  shape.growToInclude(glm::vec3(rail.getShape().getRight(), panel.getTop(), 0.0f));
  return shape;
}

void Interface::draw(const StatusReport& report)
{
  if (panel_needs_rebuild && open_item >= 0 && open_item != rail.getHelpItem())
    rebuildFlyout();

  rail.draw(open_item, pinned);

  if (open_item == rail.getHelpItem()) {
    help_panel.draw();
  } else if (open_item >= 0) {
    // l'en-tete ne sert pas a replier ici : le panneau reste deplie
    if (flyout.isMinimized())
      flyout.maximize();

    // panneau mat en relief derriere les controles, comme le repere et l'histogramme
    ofRectangle back = flyout.getShape();
    back.growToInclude(back.getTopLeft() - glm::vec3(3.0f, 3.0f, 0.0f));
    back.growToInclude(back.getBottomRight() + glm::vec3(3.0f, 3.0f, 0.0f));
    style::drawMatteBox(back);
    flyout.draw();
  }

  status_bar.draw(report);
}

ofRectangle Interface::getPanelShape() const
{
  return rail.getShape();
}

bool Interface::contains(int x, int y) const
{
  return rail.getShape().inside(x, y)
    || rail.getHelpShape().inside(x, y)
    || (open_item >= 0 && getOpenShape().inside(x, y))
    || status_bar.getShape().inside(x, y);
}

void Interface::showMessage(const std::string& text, bool warning)
{
  status_bar.showMessage(text, warning);
}

void Interface::setShowSaturation(bool show)
{
  if (show == show_saturation)
    return;

  show_saturation = show;
  panel_needs_rebuild = true;
}

void Interface::setVectorTypeName(const std::string& name)
{
  const std::string wanted = label(name);
  if (vector_type_name.getParameter().toString() != wanted)
    vector_type_name = wanted;
}

void Interface::setShowTransform(bool show)
{
  if (show == show_transform)
    return;

  show_transform = show;
  panel_needs_rebuild = true;
}

void Interface::onBackgroundGradientChanged(bool& enabled)
{
  panel_needs_rebuild = true;   // affiche ou cache la couleur du ciel
}

void Interface::onColorSpaceClicked()
{
  // le bouton affiche le mode actif : "Couleurs : RGB" ou "Couleurs : HSB"
  hsb_mode = !hsb_mode;
  color_space_button.setName(label(hsb_mode ? "Couleurs : HSB" : "Couleurs : RGB"));
  panel_needs_rebuild = true;
}

int Interface::getShadingModel() const {
  return shading_selected;
}

void Interface::setShadingModel(int model) {
  if (model == 0)
    shading_lambert = true;
  else if (model == 1)
    shading_gouraud = true;
  else if (model == 2)
    shading_phong = true;
  else if (model == 4)
    shading_toon = true;
  else if (model == 5)
    shading_gooch = true;
  else
    shading_blinn_phong = true;
}

// un seul modele d'illumination actif : cocher une case decoche les autres
void Interface::selectShading(int model) {
  shading_selected = model;
  ofxToggle * toggles[] = { &shading_lambert, &shading_gouraud, &shading_phong, &shading_blinn_phong, &shading_toon, &shading_gooch };
  for (int i = 0; i < 6; i++)
    if (i != model && *toggles[i])
      *toggles[i] = false;
}

void Interface::onShadingLambertChanged(bool& enabled) {
  if (enabled) selectShading(0);
}

void Interface::onShadingGouraudChanged(bool& enabled) {
  if (enabled) selectShading(1);
}

void Interface::onShadingPhongChanged(bool& enabled) {
  if (enabled) selectShading(2);
}

void Interface::onShadingBlinnPhongChanged(bool& enabled) {
  if (enabled) selectShading(3);
}

void Interface::onShadingToonChanged(bool& enabled) {
  if (enabled) selectShading(4);
}

void Interface::onShadingGoochChanged(bool& enabled) {
  if (enabled) selectShading(5);
}

void Interface::onTranslateModeChanged(bool& enabled) {
  if (!enabled) return;
  rotate_x_mode = false;
  rotate_y_mode = false;
  rotate_z_mode = false;
}

void Interface::onRotateXModeChanged(bool& enabled) {
  if (!enabled) return;
  translate_mode = false;
  rotate_y_mode = false;
  rotate_z_mode = false;
}

void Interface::onRotateYModeChanged(bool& enabled) {
  if (!enabled) return;
  translate_mode = false;
  rotate_x_mode = false;
  rotate_z_mode = false;
}

void Interface::onRotateZModeChanged(bool& enabled) {
  if (!enabled) return;
  translate_mode = false;
  rotate_x_mode = false;
  rotate_y_mode = false;
}
