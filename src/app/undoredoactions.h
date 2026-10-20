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
	ofColor stroke;
	float stroke_width;
	std::vector<ofColor> palette_colors;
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
