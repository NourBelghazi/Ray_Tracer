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
* Nour :

## Semaine du 28 septembre 2026

* Colombe : critère 3.3, déplacement, rotation (R) et redimensionnement (S)
des éléments sélectionnés à la souris.
* Sasha : critère 4.3, importation de modèles 3D ; critère 3.3,
translation, rotation et échelle des modèles 3D avec un gizmo.
* Clara :
* Nour :

## Semaine du 5 octobre 2026

* Colombe : critère 3.4, annuler/rétablir les transformations (Ctrl+Z et Ctrl+Y) ;
renommage de Model en model.
* Sasha :
* Clara :
* Nour :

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
* Nour :

## Semaine du 19 octobre 2026

* Colombe :
* Sasha : caméra interactive (classe Camera) qui remplace la caméra de la
scène : clic droit maintenu pour piloter, souris pour le lacet et le
tangage, W/A/S/D pour avancer, reculer et se déplacer latéralement, R/F
pour monter et descendre, Q/E pour le roulis ; grille au sol sur le plan
X/Z (axe X en rouge, axe Z en bleu) ; modèle d'arbre low-poly chargé à
l'origine de la scène au démarrage.
* Clara :
* Nour :
