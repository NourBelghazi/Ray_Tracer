# Ray Tracer — éditeur de scène 3D et moteur de rendu

Éditeur de scène 2D/3D interactif écrit en **C++17** avec **openFrameworks** et des **shaders GLSL 3.30**.
Il réunit dans une même application un éditeur (graphe de scène, outils de transformation, annuler/rétablir),
un pipeline de rendu temps réel (Lambert, Phong, Blinn-Phong, rendu en différé, éclairage HDRI, raymarching SDF)
et un **lanceur de rayons CPU** avec réflexions, réfraction et ombres douces.

Projet de session du cours IFT3100 (Infographie) de l'Université Laval, automne 2026, réalisé en équipe de trois.

![Lancer de rayons : la sphère passe en finition Miroir puis l'image est calculée](media/raytracing-render.gif)

<p align="center">
  <img src="media/raymarching.gif" width="49%" alt="Raymarching de SDF en temps réel">
  <img src="media/hdri.gif" width="49%" alt="Éclairage environnemental HDRI">
</p>

---

## Sommaire

- [Points forts](#points-forts)
- [Lancer de rayons (CPU)](#lancer-de-rayons-cpu)
- [Rendu temps réel (GLSL)](#rendu-temps-réel-glsl)
- [Géométrie : courbes, surfaces, triangulation](#géométrie--courbes-surfaces-triangulation)
- [Textures et traitement d'image](#textures-et-traitement-dimage)
- [Éditeur de scène](#éditeur-de-scène)
- [Caméra](#caméra)
- [Architecture](#architecture)
- [Compilation](#compilation)
- [Équipe et contributions](#équipe-et-contributions)

---

## Points forts

| Domaine | Ce qui est implémenté |
|---|---|
| **Lancer de rayons** | Intersections sphère, cube, cylindre, plan et rayon-triangle (modèles importés, surfaces, terrain) ; réflexions récursives (4 rebonds) ; **réfraction** (Snell-Descartes, réflexion totale interne, Fresnel de Schlick) ; **ombres douces** par échantillonnage d'une source étendue |
| **Rendu temps réel** | 4 modèles d'illumination dans un shader maison ; 7 matériaux ; 4 types de lumière ; **rendu en différé** (G-buffer, 64 lumières par pixel) ; **IBL HDRI** avec mappage de tons ; **raymarching SDF** ; rendus non photoréalistes Cartoon et Gooch ; profondeur de champ |
| **Géométrie** | Courbes de Bézier et Catmull-Rom, **surface de Bézier bicubique** déformable, **triangulation de Delaunay** (Bowyer-Watson), animation le long d'une courbe |
| **Textures** | Coordonnées UV animées, filtrage bilinéaire / trilinéaire / anisotrope, convolution 3×3, textures procédurales (bruit de Perlin, briques) |
| **Éditeur** | Graphe de scène avec groupes, sélection multiple, gizmo de transformation, **annuler/rétablir** sur toutes les actions, import d'images et de modèles 3D, palette d'harmonies, histogramme, capture d'écran et de séquences |

Environ **13 500 lignes de C++** et **750 lignes de GLSL**.

---

## Lancer de rayons (CPU)

Le bouton **Calculer l'image** (section Rendu) lance un rayon par pixel depuis la caméra courante, en perspective comme en orthogonale.
Chaque objet de la scène a son test d'intersection : sphère, cube, cylindre et plan texturé de façon analytique ;
pyramide, modèles importés, surface de Bézier, triangulation et courbes par intersection rayon-triangle.
Le plan texturé garde dans le rendu ses réglages de texture (tuilage, défilement, rotation, enveloppement).

### Réflexion

Quand un rayon touche une surface réfléchissante, un rayon réfléchi `r = d − 2(d·n)n` est relancé depuis le point d'impact,
jusqu'à 4 rebonds, et sa couleur est mélangée à celle de la surface. La finition **Miroir** (touche F) s'applique à n'importe quelle forme,
et un modèle de miroir dont seule la vitre réfléchit peut être ajouté.

![Avant et après la finition Miroir](media/raytracing-reflection.jpg)

![Miroir 3D qui reflète les objets placés devant lui](media/raytracing-mirror.jpg)

### Réfraction

La finition **Verre** suit la loi de Snell-Descartes à l'entrée et à la sortie de l'objet, gère la **réflexion totale interne**
et dose réflexion et transmission avec l'**approximation de Schlick** de l'effet Fresnel. L'indice de réfraction se règle en direct.

![Indice du verre 1,1 contre 2,4](media/raytracing-refraction.jpg)

### Ombres dures et ombres douces

Des rayons d'ombre sont lancés vers la lumière. Avec une taille de lumière non nulle, la source est échantillonnée
(16 échantillons) pour produire une pénombre réaliste. La direction de la lumière est réglable et le sol reçoit les ombres.

![Ombre dure (taille 0) contre ombre douce (taille 100)](media/raytracing-shadows.jpg)

---

## Rendu temps réel (GLSL)

### Rendu en différé

Pipeline en deux passes : une passe de géométrie remplit un **G-buffer** (couleur, position, normale, profondeur) dans des cibles de rendu multiples,
puis une passe d'éclairage calcule l'illumination **par pixel pour jusqu'à 64 lumières dynamiques**.
L'option *Afficher le G-buffer* montre les quatre tampons côte à côte.

![G-buffer : albédo, normales, profondeur et image finale](media/deferred-gbuffer.jpg)

### Éclairage environnemental (HDRI)

Deux panoramas HDR équirectangulaires servent de fond et de source de lumière : un terme diffus lu dans la direction de la normale
sur un niveau de mipmap flou, et un reflet spéculaire lu dans la direction réfléchie, plus ou moins flou selon la brillance de la finition.
Mappage de tons exponentiel et exposition réglable.

![Trois sphères miroir, brillante et mate éclairées par un HDRI](media/hdri-ibl.jpg)

### Raymarching de SDF

Sphère, boîte et tore définis par des **fonctions de distance signée**, rendus entièrement dans le fragment shader avec normales analytiques,
ombres douces et brouillard. Le rayon de chaque pixel est reconstruit avec l'inverse de la matrice vue-projection.

![Raymarching](media/raymarching.gif)

### Modèles d'illumination

Lambert, Gouraud, Phong et Blinn-Phong dans un même shader, qui gère les quatre types de lumière (ambiante, directionnelle, ponctuelle, projecteur),
les matériaux, les couleurs de sommet et les textures.

![Lambert, Gouraud, Phong et Blinn-Phong](media/illumination-models.jpg)

### Matériaux

Sept matériaux prédéfinis (or, cuivre, chrome, jade, perle, plastique rouge, caoutchouc noir) avec propriétés ambiante, diffuse,
spéculaire et brillance, applicables aux formes et aux modèles importés.

![Matériaux sur une sphère et un modèle importé](media/materials.jpg)

### Lumières multiples

Quatre lumières colorées en orbite, avec rayon, hauteur, atténuation, rotation et couleur réglables en direct.

![Quatre lumières dynamiques](media/multi-lights.gif)

### Rendu non photoréaliste

**Cartoon** (ombrage quantifié en bandes et contour de silhouette) et **Gooch** (dégradé de tons chauds vers tons froids, utilisé en illustration technique).

![Cartoon contre Gooch](media/npr-cartoon-gooch.jpg)

### Profondeur de champ

Flou de profondeur calculé dans un shader, avec mise au point par Alt+clic sur un objet.

![Profondeur de champ](media/depth-of-field.jpg)

---

## Géométrie : courbes, surfaces, triangulation

### Surface de Bézier bicubique

Grille de 4×4 points de contrôle, évaluée avec les polynômes de Bernstein en u et v ; les normales viennent du produit vectoriel des
dérivées partielles. Les points de contrôle se déplacent à la souris et la surface est recalculée en direct (et rendue par le lanceur de rayons).

![Déformation d'une surface de Bézier](media/bezier-surface.gif)

### Courbes paramétriques et animation

Courbes de **Bézier** et **Catmull-Rom**, ajoutées par défaut ou dessinées point par point dans la scène.
Un objet peut être animé le long de la courbe : position, orientation selon la tangente et interpolation de couleur, avec une durée réglable.

![Animation le long d'une courbe](media/curve-animation.gif)

### Triangulation de Delaunay

Algorithme de **Bowyer-Watson** qui transforme un nuage de points en terrain 3D ; le nuage peut être régénéré à volonté.

![Triangulation de Delaunay](media/delaunay.jpg)

---

## Textures et traitement d'image

- **Coordonnées de texture** : plan texturé avec tuilage, défilement et rotation animés des UV, enveloppement (répétition, bord étiré, miroir).
- **Filtrage** : bilinéaire, trilinéaire (mipmaps) et anisotrope.
- **Convolution** : noyaux 3×3 flou, netteté et relief, sur les images et sur les textures des objets 3D.
- **Textures procédurales** : bruit de Perlin (nuages) et briques, générés dans l'application.
- **Variantes de modèles** : couleur unie, or, cristal low-poly avec reflets de Fresnel, voxel, et texture capturée depuis une zone d'image.

<p align="center">
  <img src="media/texture-uv.jpg" width="32%" alt="Plan texturé">
  <img src="media/texture-filtering.jpg" width="32%" alt="Filtrage et convolution">
  <img src="media/procedural-perlin.jpg" width="32%" alt="Texture procédurale Perlin">
</p>
<p align="center">
  <img src="media/variant-gold.jpg" width="49%" alt="Variante or">
  <img src="media/variant-captured.jpg" width="49%" alt="Variante texture capturée">
</p>

---

## Éditeur de scène

- **Graphe de scène** : objets 2D et 3D, groupes, panneau Scène et inspecteur des propriétés.
- **Sélection** au pixel, multiple (Ctrl+clic ou rectangle), et **gizmo** de translation, rotation (par axe X/Y/Z) et échelle.
- **Annuler / rétablir** (Ctrl+Z / Ctrl+Y) pour toutes les actions : transformations, couleurs, matériaux, réglages de rendu, ajouts et suppressions.
- **Import** d'images et de modèles 3D (.obj, .fbx, .dae, .ply via Assimp), découpage et collage d'images, saturation.
- **Dessin 2D** : 7 primitives vectorielles, contours et remplissages en RGB ou HSB.
- **Couleur** : palette avec 4 harmonies (analogue, complémentaire, carrée, monochrome) et histogramme (luminance, R, G, B).
- **Capture** d'écran et de séquences d'images, enregistrées dans un fil séparé.
- **Interface** organisée en neuf sections, curseurs dynamiques selon l'outil, barre d'état et panneau d'aide avec tous les raccourcis.
- **Ambiances** : ciel en dégradé, sol semi-transparent et filtres d'image.

![Interface de l'éditeur](media/interface.jpg)

<p align="center">
  <img src="media/shapes-2d.jpg" width="49%" alt="Primitives 2D">
  <img src="media/sky-sunset.jpg" width="49%" alt="Ambiance coucher de soleil">
</p>

---

## Caméra

- Caméra orbite (zoom vers le curseur, panoramique, vues de face, de côté et de dessus) et **mode vol** (WASD, roulis).
- Trois caméras indépendantes, en perspective ou orthogonale.
- **Focus automatique** (touche `.`) : calcule la boîte et la sphère englobantes de la sélection, groupes compris, puis place la caméra à la distance
  `d = r / sin(fov / 2)` (ou ajuste l'échelle en orthogonale) avec une transition amortie.

![Focus automatique sur la sélection](media/auto-focus.gif)

---

## Architecture

```mermaid
flowchart TB
  main["main.cpp"] --> App["Application<br/>possède tous les modules"]

  subgraph UI["ui/"]
    Interface["Interface (ofxGui)"]
    Panels["Panneaux latéraux"]
  end

  subgraph TOOLS["tools/"]
    Tool["Outils<br/>Sélection · Découpage · Transformation · Primitives · Courbes"]
    CameraController["CameraController"]
  end

  subgraph APP["app/"]
    EditTracker["EditTracker"] --> History["History"]
    History --> Action["Action"]
  end

  subgraph SCENE["scene/"]
    Scene["Scene"] --> SceneObject["SceneObject<br/>Groupe · Image · Modèle · Primitive · Courbe · Surface"]
    Scene --> Camera["Camera"]
  end

  subgraph RENDER["render/"]
    Renderer["Renderer + shaders GLSL"] -->|images| Recorder["Recorder"]
    RayTracer["RayTracer (CPU)"]
  end

  subgraph COLOR["color/"]
    ColorLogic["Palette · Harmonies · Histogramme · Convolution"]
  end

  App -->|dessine| Interface
  App -->|souris, clavier| Tool
  App -->|dessine| Renderer

  Tool -->|modifie| Scene
  Tool -->|actions annulables| History
  CameraController -->|déplace| Camera
  EditTracker -->|surveille| Interface
  Panels -->|affichent| Scene
  Panels -->|utilisent| ColorLogic
  Renderer -->|lit| Scene
  RayTracer -->|lit| Scene
```

| Dossier | Rôle |
|---|---|
| [src/app/](src/app/) | Boucle principale, historique annuler/rétablir (patron Commande), animation sur courbe |
| [src/scene/](src/scene/) | Graphe de scène, objets 2D/3D, caméra |
| [src/render/](src/render/) | Rendu OpenGL, lanceur de rayons, raymarcher, enregistrement |
| [src/tools/](src/tools/) | Outils interactifs (sélection, transformation, primitives, courbes, caméra) |
| [src/ui/](src/ui/) | Interface, inspecteur, panneaux, curseurs, aide |
| [src/color/](src/color/) | Palette, harmonies, histogramme, convolution |
| [bin/data/](bin/data/) | Shaders GLSL, modèles 3D, textures, HDRI |

---

## Compilation

Prérequis : [openFrameworks 0.12.1](https://openframeworks.cc/download/) (testé sous Windows avec MSYS2 / MinGW64), addons `ofxAssimpModelLoader` et `ofxGui`.

```bash
# cloner dans le dossier apps/myApps d'openFrameworks
cd of_v0.12.1/apps/myApps
git clone https://github.com/NourBelghazi/Ray_Tracer.git
cd Ray_Tracer
make -j8
make RunRelease
```

L'aide intégrée (bouton **Aide**) liste tous les raccourcis.

---

## Équipe et contributions

Projet réalisé par Nour Belghazi, Colombe et Sasha (équipe 10). Le détail semaine par semaine est dans le [devlog](devlog.md).

**Mes contributions (Nour Belghazi)** :

- **Lancer de rayons** : réfraction (Snell-Descartes, réflexion totale interne, Fresnel de Schlick) et ombres dures et douces par rayons d'ombre.
- **Rendu en différé** : G-buffer, éclairage par pixel jusqu'à 64 lumières, visualisation des tampons.
- **Éclairage** : lumières multiples dynamiques, rendus non photoréalistes Cartoon et Gooch, sept matériaux.
- **Géométrie** : triangulation de Delaunay (Bowyer-Watson) et animation d'objets le long d'une courbe paramétrique.
- **Caméra** : focus automatique sur la sélection.
- **Éditeur** : graphe de scène et inspecteur, première interface, curseurs dynamiques, palette d'harmonies de couleurs.
- Création du dépôt, intégration des branches dans `main`, vidéos de démonstration.
