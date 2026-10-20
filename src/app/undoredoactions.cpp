#include "app/undoredoactions.h"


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
	  settings.stroke = gui.stroke_color.get();
	  settings.stroke_width = gui.stroke_width;
	  for (size_t i = 0; i < palette.size(); i++)
		  settings.palette_colors.push_back(palette.at(i));
	  return settings;
  }

  bool SettingsAction::isSame(const SceneSettings & a, const SceneSettings & b) {
	  return a.background == b.background
		  && a.stroke == b.stroke
		  && a.stroke_width == b.stroke_width
		  && a.palette_colors == b.palette_colors;
  }

  void SettingsAction::apply(const SceneSettings & settings) {
	  gui->background_color.set(settings.background);
	  gui->stroke_color.set(settings.stroke);
	  gui->stroke_width = settings.stroke_width;
	  palette->replaceWith(settings.palette_colors);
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
