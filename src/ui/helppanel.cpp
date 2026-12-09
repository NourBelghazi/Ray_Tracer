#include "ui/helppanel.h"
#include "ui/style.h"

using style::label;

void HelpPanel::setup()
{
  add("Outils", {
    { "Q", "Sélection : clic pour choisir un élément" },
    { "Ctrl+clic", "Ajouter un élément à la sélection" },
    { "Glisser", "Rectangle de sélection" },
    { "E", "Découpage d'une image (S + molette : saturation)" },
    { "W", "Transformation : glisser pour déplacer" },
    { "X / Y / Z", "Rotation autour de cet axe (puis glisser) ; S + glisser : échelle" },
    { "B", "Formes 3D : glisser sur le sol pour dessiner" },
    { "2", "Formes 2D : glisser pour dessiner" },
    { "4", "Dessiner une courbe : clic pour poser un point" },
    { "Entrée", "Terminer la courbe (au moins 5 points)" },
    { "Retour arrière", "Retirer le dernier point de la courbe" },
    { "Inspecteur", "Courbe : type, épaisseur, couleur, points" },
    { "Échap", "Revenir à la sélection (annule la courbe en cours)" } });

  add("Édition", {
    { "Ctrl+Z", "Annuler" },
    { "Ctrl+Y", "Rétablir" },
    { "Suppr", "Supprimer la sélection" },
    { "Ctrl+D", "Dupliquer la sélection" },
    { "N", "Renommer (Entrée : valider, Échap : annuler)" },
    { "Haut / Bas", "Avancer / reculer un élément 2D" },
    { "G", "Grouper la sélection (éléments de même type)" },
    { "U", "Dégrouper le groupe sélectionné" } });

  add("Fichiers", {
    { "I", "Importer une image" },
    { "M", "Importer un modèle 3D (posé sur le sol)" },
    { "Espace", "Capture d'écran (dossier bin/data)" },
    { "R", "Enregistrer une séquence d'images" } });

  add("Dessin 2D", {
    { "Couleurs : RGB", "Cliquer pour passer en HSB et inversement" },
    { "Contour", "Couleur et épaisseur du contour" },
    { "Remplissage", "Couleur de l'intérieur des formes" },
    { "Fond", "Couleur de l'arrière-plan (l'horizon en dégradé)" },
    { "Fond en dégradé", "Ciel en haut, couleur de fond à l'horizon" },
    { "Ambiance suivante", "Jour, coucher de soleil, soirée, nuit" },
    { "2", "Outil Formes 2D : glisser pour dessiner" },
    { "Clic", "Forme suivante : point, ligne, carré, rectangle," },
    { "", "triangle, cercle, ellipse (dessinée sous le curseur)" } });

  add("Créer en 3D", {
    { "B", "Outil Formes 3D : glisser sur le sol (viser le sol)" },
    { "Forme suivante", "Cube, pyramide, sphère, cylindre" },
    { "Plan texturé", "Plan avec coordonnées de texture" },
    { "Surface de Bézier", "Surface bicubique (4 x 4 points)" },
    { "Glisser un point", "Surface sélectionnée : déplacer un point de contrôle" },
    { "Triangulation", "Nuage de 60 points relié en triangles (Nouveaux points : regénérer)" },
    { "Miroir", "Reflète la scène dans le lancer de rayons" },
    { "Ajouter une courbe", "Courbe de 6 points" },
    { "Animer sur la courbe", "Les objets 3D sélectionnés suivent la courbe (re-cliquer pour arrêter)" } });

  add("Apparence", {
    { "V", "Variante d'un modèle : originale, or, cristal, voxel" },
    { "C", "Mode de couleur suivant" },
    { "Matériau suivant", "Or, cuivre, chrome, jade, perle, plastique rouge, caoutchouc noir" },
    { "F", "Finition : mat, satiné, brillant, miroir, verre" },
    { "Indice du verre", "Réfraction de la finition Verre" },
    { "Filtrage", "Texture capturée : bilinéaire, trilinéaire, anisotrope" },
    { "Convolution", "Images et textures capturées : flou, netteté, relief" },
    { "L", "Boîte de délimitation (modèles et formes 3D)" },
    { "Inspecteur", "Position, rotation, échelle, opacité" } });

  add("Caméra", {
    { "1 / 3 / 7", "Vue de face / de côté / de dessus" },
    { "0", "Réinitialiser la vue" },
    { ".", "Cadrer la sélection 3D (focus automatique)" },
    { "K", "Caméra suivante" },
    { "O", "Afficher les autres caméras" },
    { "A", "Repère XYZ" },
    { "J", "Sol (couleur et transparence : Caméra)" },
    { "Tab", "Mode vol (Tab : revenir à l'orbite)" },
    { "Vol : clic droit", "Maintenir, puis bouger la souris pour regarder" },
    { "Vol : W / S", "Avancer / reculer (clic droit maintenu)" },
    { "Vol : A / D", "Aller à gauche / à droite" },
    { "Vol : R / F", "Monter / descendre" },
    { "Vol : Q / E", "Pencher d'un côté / de l'autre" },
    { "Vol : molette", "Avancer / reculer, sans clic droit" },
    { "P", "Pavé tactile ou souris" } });

  add("Lumières", {
    { "Lumières de base", "Ambiante, directionnelle, ponctuelle, projecteur" },
    { "Lumières multiples", "4 lumières colorées (2 ponctuelles, 2 projecteurs) : rotation, rayon, hauteur, atténuation, couleur" },
    { "Illumination", "Lambert, Gouraud, Phong, Blinn-Phong, Cartoon ou Gooch (un seul actif)" },
    { "Environnement HDRI", "Image d'environnement et exposition" } });

  add("Rendu", {
    { "Lancer de rayons", "Image calculée par rayons depuis la caméra" },
    { "Ombres", "Rayons d'ombre vers la lumière ; taille de la lumière > 0 : ombres douces ; sol (J) inclus" },
    { "Échap ou Ctrl+Z", "Revenir à la scène (ou bouger la caméra)" },
    { "Raymarching", "Sphère, boîte et tore définis par SDF, en temps réel (Échap ou Ctrl+Z pour revenir)" },
    { "Rendu en différé", "G-buffer (couleur, position, normale) puis éclairage par pixel avec jusqu'à 64 lumières" },
    { "D", "Profondeur de champ" },
    { "Alt+clic", "Mise au point sur le point cliqué" },
    { "Filtre", "Noir et blanc, sépia, inversion" },
    { "H", "Histogramme" } });

  add("Souris", {
    { "Clic droit + glisser", "Tourner autour de la scène" },
    { "Clic milieu + glisser", "Déplacer la vue" },
    { "Maj + clic droit", "Déplacer la vue" },
    { "Molette", "Zoom vers le curseur" },
    { "Pavé : 2 doigts", "Tourner (Maj : déplacer)" },
    { "Pavé : pincer", "Zoom" } });

  add("Panneaux", {
    { "Barre de gauche", "Survoler pour ouvrir, cliquer pour épingler" },
    { "Scène", "Liste des éléments (clic droit : masquer)" },
    { "Inspecteur", "Propriétés de l'élément sélectionné" },
    { "Palette", "Couleurs enregistrées et harmonies" },
    { "Histogramme", "Couleurs de la sélection ou de la scène" },
    { "Barre du bas", "Outil, sélection, caméra, messages" } });

  // largeurs des colonnes : le plus long titre, la plus longue touche, le plus long texte
  for (const Group& group : groups) {
    list_width = std::max(list_width, style::textWidth(group.title));
    max_entries = std::max(max_entries, group.entries.size());
    for (const Entry& entry : group.entries) {
      key_width = std::max(key_width, style::textWidth(entry.key));
      text_width = std::max(text_width, style::textWidth(entry.text));
    }
  }
  list_width += 28.0f;
  key_width += 16.0f;
  text_width += 12.0f;
}

void HelpPanel::add(const std::string& title, const std::vector<Entry>& entries)
{
  Group group;
  group.title = label(title);
  for (const Entry& entry : entries)
    group.entries.push_back({ label(entry.key), label(entry.text) });
  groups.push_back(group);
}

void HelpPanel::place(const glm::vec2& bottom_left)
{
  this->bottom_left = bottom_left;
}

ofRectangle HelpPanel::getShape() const
{
  const float list_height = groups.size() * row_height;
  const float content_height = (max_entries + 1) * row_height;
  const float height = std::max(list_height, content_height) + 2.0f * style::padding;
  const float width = list_width + key_width + text_width + 3.0f * style::padding;
  return ofRectangle(bottom_left.x, bottom_left.y - height, width, height);
}

ofRectangle HelpPanel::getGroupShape(int index) const
{
  const ofRectangle shape = getShape();
  return ofRectangle(shape.x + style::padding, shape.y + style::padding + index * row_height, list_width, row_height);
}

ofRectangle HelpPanel::getContentShape() const
{
  const ofRectangle shape = getShape();
  const float left = shape.x + 2.0f * style::padding + list_width;
  return ofRectangle(left, shape.y + style::padding, shape.getRight() - style::padding - left, shape.height - 2.0f * style::padding);
}

bool HelpPanel::contains(int x, int y) const
{
  return getShape().inside(x, y);
}

void HelpPanel::update(int x, int y)
{
  // le groupe survole devient le groupe affiche (et le reste quand on va lire a droite)
  for (int i = 0; i < static_cast<int>(groups.size()); i++)
    if (getGroupShape(i).inside(x, y))
      current = i;
}

void HelpPanel::draw() const
{
  style::drawMatteBox(getShape());

  // liste des groupes
  for (int i = 0; i < static_cast<int>(groups.size()); i++) {
    const ofRectangle item = getGroupShape(i);
    if (i == current) {
      style::drawInsetBox(item, ofColor(0, 0, 0, 90));
      ofPushStyle();
      ofFill();
      ofSetColor(0, 130, 200);
      ofDrawRectangle(item.x, item.y + 3.0f, 3.0f, item.height - 6.0f);
      ofPopStyle();
    }
    const float text_top = item.y + (item.height - style::line_height) / 2.0f;
    style::drawTextLines({ groups[i].title }, item.x + 12.0f, text_top, i == current ? style::text : ofColor(190));
  }

  // contenu du groupe : titre, puis touche | action
  const ofRectangle content = getContentShape();
  style::drawInsetBox(content, ofColor(0, 0, 0, 60));

  const Group& group = groups[current];
  const float left = content.x + 10.0f;
  float top = content.y + (row_height - style::line_height) / 2.0f;
  style::drawTextLines({ group.title }, left, top, ofColor(120, 190, 240));
  top += row_height;

  for (const Entry& entry : group.entries) {
    style::drawTextLines({ entry.key }, left, top, ofColor(255, 210, 140));
    style::drawTextLines({ entry.text }, left + key_width, top, style::text);
    top += row_height;
  }
}
