//Historique des actions : une pile pour annuler et une pour rétablir.

#include "app/history.h"
#include "ofMain.h"

void History::push(std::unique_ptr<Action> action) 
{
	undo_stack.push_back(std::move(action));
	redo_stack.clear();
	version++;
}

void History::clear() 
{
	undo_stack.clear();
	redo_stack.clear();
	version++;
}

void History::undo()
{
	if (undo_stack.empty())
  {
		return;
	}

	undo_stack.back()->undo();
	redo_stack.push_back(std::move(undo_stack.back()));
	undo_stack.pop_back();
	version++;
}

void History::redo() 
{
	if (redo_stack.empty())
		return;

	redo_stack.back()->redo();
	undo_stack.push_back(std::move(redo_stack.back()));
	redo_stack.pop_back();
	version++;
}

int History::getVersion() const
{
  return version;
}
