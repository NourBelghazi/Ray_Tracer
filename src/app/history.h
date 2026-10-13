//Historique des actions : une pile pour annuler et une pour rétablir.

#pragma once

#include "app/action.h"
#include <memory>
#include <vector>

class History 
{
public:
	void push(std::unique_ptr<Action> action);
	void clear();
	void undo();
	void redo();
	int getVersion() const;

private:
	int version = 0;
	std::vector<std::unique_ptr<Action>> undo_stack;
	std::vector<std::unique_ptr<Action>> redo_stack;
};
