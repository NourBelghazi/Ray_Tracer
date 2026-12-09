#include "app/edittracker.h"

void EditTracker::setup(Scene * scene, Interface * gui, Palette * palette, History * history) {
	this->scene = scene;
	this->gui = gui;
	this->palette = palette;
	this->history = history;
}

void EditTracker::update(bool mouse_over_interface) {
	const bool pressed = ofGetMousePressed();

	if (pressed && !was_pressed)
		pressed_on_interface = mouse_over_interface;

	if (!pressed && was_pressed && pressed_on_interface) {
		commit();
		pressed_on_interface = false;
	}

	if (!pressed)
		takeSnapshot();

	was_pressed = pressed;
}

void EditTracker::rename(SceneObject & target, const std::string & new_name) {
	TransformState before = TransformAction::capture(target);
	target.name = new_name;
	TransformState after = TransformAction::capture(target);

	if (!TransformAction::isSame(before, after))
		history->push(std::make_unique<TransformAction>(
			std::vector<SceneObject *> { &target },
			std::vector<TransformState> { before },
			std::vector<TransformState> { after }));
}

void EditTracker::takeSnapshot() {
	snapshot_elements.clear();
	snapshot_states.clear();
	scene->forEach([this](SceneObject & object, int) {
		snapshot_elements.push_back(&object);
		snapshot_states.push_back(TransformAction::capture(object));
	});
	snapshot_settings = SettingsAction::capture(*gui, *palette);
	snapshot_version = history->getVersion();
}

void EditTracker::commit() {
	if (history->getVersion() != snapshot_version)
		return;

	std::vector<SceneObject *> changed;
	std::vector<TransformState> before;
	std::vector<TransformState> after;

	for (size_t i = 0; i < snapshot_elements.size(); i++) {
		if (ignore && ignore(snapshot_elements[i]))
			continue;
		TransformState now = TransformAction::capture(*snapshot_elements[i]);
		if (!TransformAction::isSame(now, snapshot_states[i])) {
			changed.push_back(snapshot_elements[i]);
			before.push_back(snapshot_states[i]);
			after.push_back(now);
		}
	}

	if (!changed.empty())
		history->push(std::make_unique<TransformAction>(changed, before, after));

	SceneSettings settings_now = SettingsAction::capture(*gui, *palette);
  if (!SettingsAction::isSame(settings_now, snapshot_settings))
    history->push(std::make_unique<SettingsAction>(gui, palette, snapshot_settings, settings_now));
}
