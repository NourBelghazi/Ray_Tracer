#include "ui/hierarchypanel.h"
#include "ui/style.h"

void HierarchyPanel::setup(Scene& scene)
{
  this->scene = &scene;
}

void HierarchyPanel::place(const glm::vec2& top_left, float width)
{
  this->top_left = top_left;
  this->width = width;
}

void HierarchyPanel::draw() const
{
  const std::vector<Row> rows = collectRows();
  const ofRectangle shape = getShape();

  style::drawMatteBox(shape);

  drawHeader();
  drawRows(rows);

  const float hints_top = getRowRect(rows.size()).getTop() + style::padding;
  style::drawTextLines(usage_hints, shape.getLeft() + style::padding, hints_top, style::hint_text);
}

bool HierarchyPanel::contains(int x, int y) const
{
  return getShape().inside(x, y);
}

void HierarchyPanel::mousePressed(int x, int y, int button)
{
  std::optional<Row> row = findRowAt(x, y);
  if (!row)
    return;

  if (button == OF_MOUSE_BUTTON_RIGHT) {
    row->object->visible = !row->object->visible;
    return;
  }

  scene->clearSelection();
  row->object->selected = true;
}

ofRectangle HierarchyPanel::getShape() const
{
  const float rows_height = scene->count() * row_height;
  const float hints_height = style::getTextLinesHeight(usage_hints.size());
  return ofRectangle(top_left.x, top_left.y, width, header_height + rows_height + hints_height + 2.0f * style::padding);
}

std::vector<HierarchyPanel::Row> HierarchyPanel::collectRows() const
{
  std::vector<Row> rows;
  scene->forEach([&rows](SceneObject& object, int depth) { rows.push_back({ &object, depth }); });
  return rows;
}

ofRectangle HierarchyPanel::getRowRect(size_t index) const
{
  return ofRectangle(top_left.x, top_left.y + header_height + index * row_height, width, row_height);
}

std::optional<HierarchyPanel::Row> HierarchyPanel::findRowAt(int x, int y) const
{
  const std::vector<Row> rows = collectRows();
  for (size_t i = 0; i < rows.size(); i++) {
    if (getRowRect(i).inside(x, y))
      return rows[i];
  }
  return std::nullopt;
}

std::string HierarchyPanel::describe(const Row& row) const
{
  const std::string branch_marker = row.object->getChildren().empty() ? "  " : "+ ";
  const std::string hidden_marker = row.object->visible ? "" : " (masque)";
  return branch_marker + row.object->name + hidden_marker;
}

void HierarchyPanel::drawHeader() const
{
  // fine ligne sous le titre, comme l'histogramme
  ofPushStyle();
  ofSetColor(0, 0, 0, 120);
  ofDrawLine(top_left.x + style::padding, top_left.y + header_height, top_left.x + width - style::padding, top_left.y + header_height);
  ofPopStyle();

  style::drawTextLines({ "Scène" }, top_left.x + style::padding, top_left.y + style::padding, style::text);
}

void HierarchyPanel::drawRows(const std::vector<Row>& rows) const
{
  for (size_t i = 0; i < rows.size(); i++) {
    const ofRectangle rect = getRowRect(i);

    if (rows[i].object->selected) {
      ofPushStyle();
      ofFill();
      ofSetColor(style::selection_highlight);
      ofDrawRectangle(rect);
      ofPopStyle();
    }

    const float text_left = rect.getLeft() + style::padding + rows[i].depth * indent;
    const ofColor& text_color = rows[i].object->visible ? style::text : style::muted_text;
    style::drawTextLines({ describe(rows[i]) }, text_left, rect.getTop() + 2.0f, text_color);
  }
}
