// Surveille les modifications faites avec les panneaux de l'interface
// (inspecteur, couleurs, palette, hierarchie) et les ajoute a l'historique.

#pragma once

#include "app/history.h"
#include "app/undoredoactions.h"
#include "ofMain.h"
#include "scene/scene.h"
#include "ui/interface.h"
#include "color/palette.h"

class EditTracker {
public:
	void setup(Scene * scene, Interface * gui, Palette * palette, History * history);
	void update(bool mouse_over_interface);
	void rename(SceneObject & target, const std::string & new_name);

	// objets a ne pas inscrire dans l'historique (ex. animes par une courbe, 8.5)
	std::function<bool(const SceneObject *)> ignore;

private:
	Scene * scene = nullptr;
	Interface * gui = nullptr;
	Palette * palette = nullptr;
	History * history = nullptr;

	std::vector<SceneObject *> snapshot_elements;
	std::vector<TransformState> snapshot_states;
	SceneSettings snapshot_settings;
	int snapshot_version = 0;

	bool was_pressed = false;
	bool pressed_on_interface = false;

	void takeSnapshot();
	void commit();
};
