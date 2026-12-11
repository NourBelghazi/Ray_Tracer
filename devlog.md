# Devlog Projet de session IFT3100A26

Résumé hebdomadaire des contributions de chaque membre de l'équipe.

## Semaine du 21 septembre 2026

* Colombe : implémentation du critère 1.1 (importation interactive d'images,
raccourci clavier et bouton dans l'interface) et du critère
2.2 (paramètres d'outils de dessin, épaisseur et couleurs en
RGB/HSB pour contour, remplissage et fond) ; diagnostic de
l'architecture actuelle (Renderer, Interface) ;
rédaction d'un rapport de suivi pour l'équipe.
* Sasha : mise en place du projet ; critère 1.3, crop d'une ou plusieurs
images collé comme nouvelle image, avec ajustement de la saturation ;
critère 3.2, sélection multiple par rectangle et suppression des éléments ; refactorisation
de l'architecture du projet.
* Clara :
* Nour : création du dépôt GitHub de l'équipe et premier commit ;
configuration du .gitignore pour l'environnement de développement
(MSYS2, fichiers de projet et de compilation exclus).

## Semaine du 28 septembre 2026

* Colombe : critère 3.3, déplacement, rotation (R) et redimensionnement (S)
des éléments sélectionnés à la souris.
* Sasha : critère 4.3, importation de modèles 3D ; critère 3.3,
translation, rotation et échelle des modèles 3D avec un gizmo.
* Clara :
* Nour : critère 1.4, palette de couleurs avec 4 harmonies (analogue,
complémentaire, carrée, monochrome), clic pour le remplissage et clic droit
pour le fond ; critère 2.1, curseur dynamique (6 curseurs selon l'outil
actif et l'élément survolé, classe CursorManager) ; critère 2.5, première
interface (barre d'outils, barre d'état, contrôles de couleur, style commun) ;
critère 3.1, graphe de scène (SceneObject, groupes, panneau Scène et
inspecteur) ; standardisation de l'encodage UTF-8 et des fins de ligne.

## Semaine du 5 octobre 2026

* Colombe : critère 3.4, annuler/rétablir les transformations (Ctrl+Z et Ctrl+Y) ;
renommage de Model en model.
* Sasha :
* Clara :
* Nour : pas de nouvelle contribution au code cette semaine.

## Semaine du 12 octobre 2026

* Colombe : fusion de la branche de Nour dans main et correction des bugs
d'intégration ; critère 3.4 complété : annuler/rétablir toutes les actions
qui modifient les éléments visuels (transformations, couleurs de remplissage,
de contour et de fond, épaisseur, palette, visibilité, renommage, suppression,
grouper/dégrouper, ordre d'affichage, import d'image et de modèle 3D, collage) ;
ajout des boutons Supprimer, Monter, Descendre et Renommer, d'une boîte de
renommage intégrée et des raccourcis Suppr et flèches ↑/↓ ;
slider d'échelle relatif pour la sélection multiple.
Critère 4.4 (variantes) : éclairage de la scène 3D (lumière ponctuelle et
ambiante) ; duplication des images et des modèles (Ctrl+D) ; 5 variantes d'un
modèle 3D (touche V) : couleur unie, or, cristal (low-poly à facettes,
transparent, arêtes et reflets de Fresnel), voxel et texture capturée (une
zone découpée devient un motif répété sur le modèle, touche T dans l'outil
de découpage) ; couleurs du modèle lues dans sa texture, 3 modes de couleur
(touche C), opacité réglable, variante et mode affichés dans l'inspecteur.
Amélioration du 3.2 (Sasha) : sélection précise au pixel, Ctrl+clic, groupes
limités à 2D ou 3D, correction du découpage cassé par le picking.
Scène vide au démarrage.
* Sasha :
* Clara :
* Nour : pas de nouvelle contribution ; la branche des critères 1.4, 2.1,
2.5 et 3.1 a été fusionnée dans main par Colombe.

## Semaine du 19 octobre 2026

* Colombe : critère 1.2 (capture d'écran avec Espace, séquence d'images
avec R, enregistrement dans un fil séparé) ; critère 1.5 (histogramme
de la sélection ou de la scène : luminosité, R, G, B, superposition,
échelle log, statistiques) ; critère 4.2 (outil Formes 3D : cube,
pyramide, sphère, cylindre posés sur le sol, finitions) ; critère 5.2
(3 caméras avec leurs propres attributs, caméra suivante, affichage des
autres caméras) ; critère 5.5 (profondeur de champ dans un shader,
mise au point par Alt+clic) ; critère 5.1 : caméra orbite (zoom vers le
curseur, vues 1/3/7, pavé tactile) fusionnée avec le mode vol de Sasha.
Critère 2.3 de Clara complété : 7 formes 2D, outil Formes 2D, contour
modifiable, annulation. Amélioration du 4.1 (Clara) : correction du
style, boîtes aussi sur les formes 3D. Amélioration du 2.5 (Nour) :
nouvelle interface (barre de gauche par sections, barre d'état avec
messages, panneau d'aide, thème commun). Rotation par axe X / Y / Z (3.3).
Extras : filtres, sol semi-transparent, ciel en dégradé et ambiances.
Corrections : plantage de l'histogramme en mode Sélection, touches Ctrl
et Alt bloquées après Ctrl+D, Ctrl+V. Document de design complété.
* Sasha : caméra interactive (classe Camera) qui remplace la caméra de la
scène : clic droit maintenu pour piloter, souris pour le lacet et le
tangage, W/A/S/D pour avancer, reculer et se déplacer latéralement, R/F
pour monter et descendre, Q/E pour le roulis ; grille au sol sur le plan
X/Z (axe X en rouge, axe Z en bleu) ; modèle d'arbre low-poly chargé à
l'origine de la scène au démarrage.
* Clara : critère 2.3 (première version) et critère 4.1 (boîtes de
délimitation) ; a quitté le cours le 22 octobre 2026.
* Nour : critère 5.4, focus automatique (touche « . » ou bouton Cadrer la
sélection) : boîte englobante des éléments 3D sélectionnés, groupes compris,
caméra recentrée et reculée pour tout voir, en perspective comme en
orthogonale, avec une transition fluide ; vidéo de démonstration du TP1
(enregistrement de tous les critères, montage, titres et musique).

## Semaine du 9 novembre 2026

* Colombe : critère 6.1 (coordonnées de texture) : nouvel objet Plan
texturé (Formes 3D, bouton Plan texturé, annulable), avec un mapping
modifiable en direct dans l'inspecteur : tuilage (proportion), défilement
X/Y et rotation des coordonnées (animation), enveloppement (répétition,
clamp, miroir) et filtrage (nearest / linéaire) ; choix de la texture
appliquée (brique, damier, spirale). Critère 6.4 (texture procédurale) :
deux textures générées par algorithme dans l'application, et non chargées
d'un fichier : bruit de Perlin (effet nuages, détail et couleur réglables)
et briques procédurales (taille et couleur réglables) ; le type de chaque
texture (chargée ou procédurale) est indiqué dans l'inspecteur.

* Sasha : critère 6.2 (filtrage) : 3 algorithmes de filtrage appliqués à
la texture capturée des modèles et des formes 3D : bilinéaire,
trilinéaire (mipmaps générés à chaque mise à jour de la texture) et
anisotrope (anisotropie maximale du GPU) ; réglage propre à chaque objet,
bouton Filtrage de texture suivant (Modèles 3D), mode affiché dans
l'inspecteur, annulable (Ctrl+Z). Traitement d'image par convolution
(noyaux 3×3) : flou, netteté et relief, sur les images 2D et sur la
texture capturée des modèles et des formes 3D ; bouton Convolution
suivante (Édition), inspecteur, annulation. Correction de performance :
la scène tombait à environ 19 images par seconde dès qu'une forme 3D était
ajoutée, car le matériau recréé à chaque image forçait la recompilation
de ses shaders ; le matériau est maintenant conservé par objet.

* Nour : Critère 7.2 (matériaux) : sept matériaux prédéfinis (or, cuivre,
chrome, jade, perle, plastique rouge et caoutchouc noir) avec leurs
propriétés ambiante, diffuse, spéculaire et brillance, applicables aux
formes 3D et aux modèles importés via le bouton Matériau suivant, nom
affiché dans l'inspecteur et annulable (Ctrl+Z).

## Semaine du 16 novembre 2026

* Colombe : Critère 7.3 (types de lumière) : quatre lumières de types différents dans
la scène, une ambiante, une directionnelle (teinte orangée), une ponctuelle
et un projecteur (cône bleuté dirigé vers l'origine) ; chacune s'active ou
se désactive dans le menu Rendu, de façon annulable (Ctrl+Z).

* Sasha :
  
* Nour : Critère 7.4 (lumières multiples) : quatre lumières dynamiques
simultanées dans le menu Rendu (Lumières multiples (4)) avec réglages de
rotation, rayon, hauteur, atténuation, sélection de la lumière à régler et
couleur modifiable en direct. Critère 7.5 (modèle non réaliste) : deux
modèles d'illumination non photoréalistes dans le shader GLSL, Cartoon
(bandes quantifiées et contour de silhouette) et Gooch (dégradé de tons
chauds vers tons froids), sélectionnables dans le menu Rendu.

## Semaine du 23 novembre 2026

* Colombe : Critère 8.2 (courbe paramétrique) : deux types de courbes
définies par des points de contrôle, Bézier et Catmull-Rom (la courbe
Catmull-Rom passe par tous les points). Dans le menu Outils, Courbe par
défaut ajoute une courbe de 6 points, et Dessiner une courbe (touche 4)
permet de poser ses propres points en cliquant dans la scène (au moins 5,
Entrée pour terminer, Retour arrière pour retirer le dernier point).
L'inspecteur permet de changer le type de courbe, la résolution,
l'épaisseur, la couleur, d'afficher ou cacher les points de contrôle et de
les replacer au hasard. Toutes les modifications sont annulables (Ctrl+Z)
et les raccourcis sont dans l'Aide.

* Sasha : Critère 7.1 (modèles d'illumination) : quatre modèles
d'illumination calculés dans un shader maison (GLSL), Lambert (diffus
seulement), Gouraud (éclairage calculé aux sommets puis interpolé), Phong
(reflet spéculaire par le vecteur réfléchi) et Blinn-Phong (reflet par le
vecteur médian). Le shader tient compte des quatre types de lumière
(ambiante, directionnelle, ponctuelle et projecteur avec son cône), des
matériaux et finitions, des couleurs de sommet et des textures ; il
s'applique aux formes 3D, aux modèles importés et à leurs variantes. Le
modèle se choisit dans le menu Rendu (un seul actif à la fois, Blinn-Phong
par défaut), de façon annulable (Ctrl+Z), et il est indiqué dans l'Aide.

* Nour : Critère 8.1 (triangulation) : triangulation de Delaunay
(algorithme de Bowyer-Watson) d'un nuage de points en terrain 3D, boutons
Triangulation de Delaunay et Nouveaux points dans Formes 3D pour régénérer
le maillage, annulable (Ctrl+Z). Critère 8.5 (courbe d'animation) :
animation d'objets le long d'une courbe paramétrique (Animer sur la courbe
dans Outils) avec suivi de position, orientation selon la tangente,
interpolation de couleur et réglage de la Durée d'un aller (tweening).

## Semaine du 30 novembre 2026

* Colombe : Critère 9.1 (intersection) : lancer de rayons sur la scène
depuis la caméra, avec le bouton Lancer de rayons dans le menu Rendu.
Intersections calculées pour la sphère, le cube, le cylindre et le plan
texturé, et rayon-triangle pour la pyramide, les modèles 3D et la courbe.
Le plan texturé affiche sa texture dans le rendu avec ses réglages (tuilage,
défilement, rotation, enveloppement). L'image se ferme avec Échap, Ctrl+Z,
en bougeant la caméra ou dès que la scène est modifiée. Dans l'inspecteur du
plan texturé, la texture et l'enveloppement se changent maintenant avec des
boutons.

* Colombe : Critère 10.4 (raymarching) : bouton Raymarching dans le menu Rendu.
Une sphère, une boîte et un tore définis par des fonctions de distance signée
(SDF) sont affichés en temps réel sur un sol en damier, avec des ombres douces
et un léger brouillard. Le rayon de chaque pixel est reconstruit avec l'inverse
de la matrice vue-projection, ce qui fonctionne aussi en projection orthogonale.
La vue se ferme avec Échap, Ctrl+Z ou dès que la scène est modifiée, comme pour
le lancer de rayons.

* Sasha : Critère 8.3 (surface paramétrique) : surface de Bézier bicubique
définie par une grille de 4 x 4 points de contrôle. Chaque point de la
surface est calculé avec les polynômes de Bernstein cubiques en u et en v,
et la normale avec le produit vectoriel des dérivées partielles, ce qui
permet l'éclairage avec les quatre modèles d'illumination. La surface est
échantillonnée en un maillage de triangles, qui est aussi rendu par le
lancer de rayons. Le bouton Surface de Bézier dans le menu Formes 3D en
ajoute une. Quand elle est sélectionnée, sa grille de contrôle s'affiche et
on peut glisser ses points avec l'outil Sélection pour déformer la surface
(dans le plan face à la caméra). L'ajout et chaque déplacement de point sont
annulables (Ctrl+Z), et c'est indiqué dans l'Aide.

* Sasha : Critère 9.2 (réflexion) : le lancer de rayons suit maintenant les
reflets. Quand un rayon touche une surface réfléchissante, un rayon réfléchi
est lancé (r = d - 2(d.n)n) depuis le point touché, jusqu'à 4 rebonds, et sa
couleur est mélangée à celle de la surface. Deux éléments réfléchissent : la
vitre du miroir (bouton Miroir dans le menu Modèles 3D, modèle
mirror/mirror.obj, seul le verre réfléchit, pas le cadre) et les formes 3D
avec la nouvelle finition Miroir (touche F), par exemple une sphère chromée.
Ajout et changement de finition annulables (Ctrl+Z), indiqués dans l'Aide.

* Nour : Critère 9.3 (réfraction) : nouvelle finition Verre (touche F) dans
le lancer de rayons avec loi de Snell-Descartes, réflexion totale interne,
effet Fresnel de Schlick, curseur Indice du verre dans Rendu et mise à jour
de l'Aide. Critère 9.4 (ombrage) : ombrage par lancer de rayons avec rayons
d'ombre, option Ombres (lancer de rayons), ombres dures et ombres douces
(taille de lumière réglable), direction lumineuse réglable et réception des
ombres sur le sol (J).

## Semaine du 7 décembre 2026

* Colombe : réorganisation de l'interface en neuf sections (Outils, Édition,
Fichiers, Dessin 2D, Créer en 3D, Apparence, Caméra, Lumières et Rendu),
avec des sous-titres qu'on peut replier dans chaque panneau (par exemple
Lancer de rayons, Rendu en différé et Profondeur de champ dans Rendu). Les
boutons mal placés ont été déplacés (Matériau, Convolution, courbe), les
libellés répétitifs raccourcis, et l'Aide suit les mêmes sections.
Annuler / rétablir pour les réglages des lumières multiples (7.4), du rendu
en différé (10.2), des ombres (9.4), de l'indice du verre (9.3), de la durée
de l'animation sur courbe (8.5) et pour le bouton Nouveaux points de la
triangulation (8.1). Ajout de la triangulation dans le lancer de rayons. Les
lumières du rendu en différé montent plus haut et portent plus loin.
Exception ajoutée au .gitignore pour garder les modèles .obj de bin/data
dans le dépôt.
Tests de l'application après l'intégration des critères du TP2 : compilation
sous Windows, chaque section de l'interface, annuler / rétablir, lancer de
rayons (verre et ombres), rendu en différé, raymarching et courbe
d'animation.
L'éclairage HDRI (10.3) s'applique aussi aux modèles importés, comme l'arbre
et le miroir.

* Sasha : Critère 10.3 (éclairage environnemental) : deux images HDRI
(cloître et ruines de l'abbaye de Bellapais, fichiers .hdr dans
bin/data/hdri) éclairent la scène. Le curseur Environnement HDRI du menu
Rendu choisit l'image (0 pour aucune) et le curseur Exposition HDRI règle son
intensité. L'image, en projection équirectangulaire, est affichée comme fond
qui tourne avec la caméra. Dans le shader d'illumination, chaque surface
reçoit la lumière de l'environnement : un terme diffus lu dans la direction
de la normale sur un niveau de mipmap flou, et un reflet lu dans la direction
réfléchie, plus ou moins flou selon la brillance de la finition (net pour
Miroir, flou pour Mat). Le résultat passe par un mappage de tons
exponentiel, comme le fond. Les deux réglages sont annulables (Ctrl+Z).

* Nour : Critère 10.2 (rendu en différé) : pipeline de rendu en différé
dans le menu Rendu avec G-buffer (couleur, position, normales, profondeur),
éclairage par pixel jusqu'à 64 lumières dynamiques et visualisation des
quatre quadrants du G-buffer (Afficher le G-buffer). Fusion et intégration
des branches dans main. Vidéo de démonstration du TP2 : découpage, capture
de l'ensemble des 19 critères, écrans partagés comparatifs, annotations,
titres, sous-titres en français et montage final en 1080p H.264 avec
musique libre de droits.
