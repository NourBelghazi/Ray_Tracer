//Historique des actions : une pile pour annuler et une pour rétablir.

#include "app/history.h"
#include "ofMain.h"

void History::push(std::unique_ptr<Action> action) 
{
	undo_stack.push_back(std::move(action));
	redo_stack.clear();
	version++;
	ofLog() << "<history::push> " << undo_stack.size() << " action(s)";
}

void History::clear() 
{
	undo_stack.clear();
	redo_stack.clear();
	version++;
	ofLog() << "<history::clear> historique vide !";
}

void History::undo()
{
	if (undo_stack.empty())
  {
		ofLog() << "<history::undo> rien a annuler";
		return;
	}

	undo_stack.back()->undo();
	redo_stack.push_back(std::move(undo_stack.back()));
	undo_stack.pop_back();
	version++;
	ofLog() << "<history::undo> reste " << undo_stack.size() << " action(s)";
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
