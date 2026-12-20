# Open RPG Maker 2K3 — Fork Qt6/SDL2 (non-officiel) / Unofficial Qt6/SDL2 Fork

> 🇫🇷 Ceci est un fork **non-officiel** d'Open RPG Maker 0.2.3, remis à jour
> pour fonctionner sur les systèmes modernes, sous le nom **Open RPG Maker
> 2K3** (version 0.2.5). Il n'est pas affilié à l'auteur d'origine.
>
> 🇬🇧 This is an **unofficial** fork of Open RPG Maker 0.2.3, updated to run
> on modern systems, under the name **Open RPG Maker 2K3** (version
> 0.2.5). It is not affiliated with the original author.

---

## 🇫🇷 Français

### Qu'est-ce que c'est ?

[Open RPG Maker](https://sourceforge.net/projects/openrpgmaker/) est un
éditeur de jeux de rôle gratuit et open source, créé par **Justin
"Tuxinator" Davis**, reprenant les fonctionnalités des éditeurs RPG Maker
2000/2003. Le projet d'origine, dont la dernière version (0.2.3) date de
2014, ne compilait et ne fonctionnait plus sur les systèmes Linux
modernes (Qt4 n'est plus disponible dans les dépôts des distributions
récentes) ni via son moteur audio d'origine (FMOD, propriétaire).

Ce fork corrige ces problèmes pour permettre à quiconque de continuer à
faire tourner, tester et améliorer ce logiciel. Il s'appelle désormais
**Open RPG Maker 2K3** ; sa numérotation (0.2.5) lui est propre et est
indépendante de celle du projet d'origine, dont la dernière version est
la 0.2.3.

### Attribution et licence

Ce projet reste sous licence **GNU General Public License** (GPLv2 ou
ultérieure, telle que publiée par l'auteur d'origine). Tout le mérite du
travail de conception original revient à **Justin "Tuxinator" Davis**
(tuxdavis@gmail.com) et aux contributeurs ayant participé à la création
de tous les visuels et graphiques : krkrbs420, Andrés Montalvo alias
Ingfrith et Gambit. Open RPG Maker 2K3 est le nouveau nom donné à ce fork. Ce fork n'est ni approuvé ni supervisé par l'auteur
d'origine — c'est un travail de maintenance communautaire, publié dans
le même esprit de partage que le projet initial.

### Historique des corrections apportées par ce fork

**Portage Qt6**
- Migration de `QRegExp` vers `QRegularExpression` et des validateurs associés
- Remplacement de QtWebKit par `QTextBrowser` pour le manuel d'aide
- Build `qmake6` et chemins des en-têtes UI et des plugins corrigés

**Renommage en Open RPG Maker 2K3 (version 0.2.5)**
- Nom d'affichage « Open RPG Maker 2K3 » (fenêtres, menus, messages,
  manuel d'aide) et version 0.2.5
- Exécutable `OpenRPGMaker2K3`, fichier de projet `OpenRPGMaker2K3.pro` et
  archives `openrpgmaker2k3-0.2.5-…`
- Dossier utilisateur `~/.OpenRPGMaker` renommé en `~/.OpenRPGMaker2K3`,
  avec **migration automatique** au premier lancement (le dossier est
  renommé s'il existe et que le nouveau n'existe pas encore) ; sous
  Windows, le dossier est celui du profil utilisateur
- Identifiants XML (par exemple `openrpgmaker-commonevent`) et extension
  `.orpgmresource` **inchangés**, pour que les projets existants restent
  lisibles
- Mentions de l'auteur d'origine, licence GPL et crédits conservées ; image
  de lancement modifiée (voir « Crédits »)
- **Migration corrigée** : les chemins mémorisés dans `config.xml` (dossier
  des projets, dernier projet ouvert) pointaient encore vers l'ancien
  dossier, ce qui rendait les anciens projets introuvables et faisait créer
  les nouveaux à un mauvais endroit. Ils sont maintenant convertis vers
  `.OpenRPGMaker2K3` ; si un dossier de projet est choisi à la place du
  dossier qui contient les projets, son dossier parent est utilisé
- Les fenêtres de choix de dossier (ouvrir ou créer un projet) s'ouvrent
  dans le dossier des projets, et le champ « Project Path » est mis à jour
  après un parcours
- Manuel d'aide : deux entrées d'index sans « / » initial (`Terrain::GridDepth`
  et `MapSprites`) corrigées ; page « Using the World Map Generator »
  rédigée (elle était vide)
- Icône `openrpgmaker.ico` intégrée à l'exécutable Windows (`RC_ICONS`)
- Logo de la boîte « À propos » : « Open RPG Maker 2K3 »

**Portage Qt4 → Qt5**
- Modules Qt manquants (`webkitwidgets`, `widgets`, `printsupport`) ajoutés
  aux fichiers `.pro`
- `QHeaderView::setResizeMode` renommé en `setSectionResizeMode` (17
  fichiers)
- Includes Qt explicites ajoutés là où Qt4 les incluait implicitement
  (`QRegExpValidator`, `QMimeData`, `QDrag`)
- Système de plugins Qt4 obsolète (`Q_EXPORT_PLUGIN2`) migré vers le
  système Qt5 (`Q_PLUGIN_METADATA`) dans les 7 plugins d'import

**Remplacement du moteur audio FMOD (propriétaire) par SDL2_mixer (zlib)**
- Nouveau `AudioManager` réécrit intégralement sur SDL2/SDL2_mixer,
  interface publique identique à l'originale (aucun appelant à modifier)
- Le dossier `fmodex/` (bibliothèque et en-têtes propriétaires) a été
  entièrement retiré du dépôt
- `run.sh` nettoyé : il ne référence plus `fmodex/lib` et se lance depuis
  n'importe quel dossier
- `install_fmod.sh` (obsolète, copiait la bibliothèque FMOD retirée)
  remplacé par `install_deps.sh`, qui installe les dépendances Debian/Ubuntu

**Fonctionnalités implémentées par ce fork**
- **Database > Common Events** (jamais implémenté par l'auteur d'origine) :
  modèle de données (nom, déclencheur, interrupteur, commandes),
  onglet complet et navigateur de commandes dédié. Les 10 commandes qui
  exigent une carte utilisent la carte sélectionnée dans l'éditeur comme
  carte de référence, et sont grisées si aucune carte valide n'existe.
  Le moteur initial ne lit pas encore les Common Events : leur déclencheur
  et leur interrupteur n'ont pas d'effet à l'exécution. Les messages des
  événements de carte de base sont en revanche pris en charge. Détails et
  limites : `UNIMPLEMENTED_FEATURES.md`.
- **Database > Monster Groups** (jamais implémenté par l'auteur d'origine) :
  gestion des groupes, alignement, habitat par terrain et disposition des
  monstres, avec sauvegarde dans le projet.
- **Moteur de jeu — base Qt6, collisions mono-couche et messages d'événements** :
  chargement des cartes XML et de leurs événements, rendu des tuiles,
  déplacement au clavier avec passabilité directionnelle sur la couche
  principale des cartes à une couche, et changement de carte. Les événements
  `onLoadEvent`, `autoStart` et `actionKey` affichent le texte des commandes
  `displayMessage`. **Game > Test Play** lance le moteur avec le projet
  courant ; les préconditions, les sprites et déplacements des événements,
  les autres commandes, les combats, la priorité des couches multiples,
  l'audio et la sauvegarde restent à implémenter.
- **Project > Create Game Disk** : export du projet avec le moteur, les
  ressources et les lanceurs, dans un dossier de destination vide.

**Bugs corrigés (trouvés lors de tests fonctionnels approfondis)**
- **Crash mémoire** à l'import de tileset RM2K3 (`importrm2k3tileset.cpp`)
  : boucle de 32 itérations écrivant hors limites d'un tableau de 24
  cases (`NUM_PHASES`), corrompant le tas
- **Désynchronisation d'interface** dans la base de données "Items" :
  after fermeture/réouverture, le panneau affiché ne correspondait plus
  au type d'objet sélectionné (dépendance incorrecte à un signal Qt qui
  ne se déclenche pas toujours)
- **Crash** à l'ouverture de l'onglet "Classes" de la base de données :
  même bug de boucle 32 vs 24 que le tileset, dans un fichier différent
  (`database_classes.cpp`, 6 occurrences)
- **Échec silencieux** de l'import "Monster" sur des images en vraie
  couleur : appel à `QImage::pixelIndex()` sans vérifier que l'image est
  bien en mode palette
- **Imports RM2K3** : les images illisibles ou aux dimensions incorrectes
  sont maintenant rejetées avec un message d'erreur explicite, au lieu d'un
  échec silencieux ou d'un accès invalide.
- **Préparation à Qt 6** : les 184 avertissements d'API dépréciées de Qt 5.15
  (`QString::SkipEmptyParts`, `split()`, `QFlags` initialisé par `0`,
  `QLineF::intersect`, `resetMatrix`, `QList::swap`, `QDir::operator=`) sont
  éliminés avec leurs équivalents modernes (`Qt::SkipEmptyParts`,
  `QGraphicsItem::GraphicsItemFlags()`, `intersects`, `resetTransform`,
  `swapItemsAt`, `setPath`), au comportement identique. **Qt 6 est
  maintenant la version cible du projet**
- Avertissements du compilateur Windows : trois `break` manquants ajoutés
  dans `clipboard.cpp` et `MenuTableItem::getItemNode()` (classe inachevée)
  renvoie désormais un nœud XML valide au lieu de ne rien renvoyer
- **Plantage des générateurs de cartes aléatoires** (World Map, Dungeon-Like
  Structure et Maze) : trois fonctions (`createContinent`, `fillArea` et
  `generateMaze`) étaient récursives avec une profondeur proportionnelle à la
  taille de la carte (jusqu'à plusieurs dizaines de milliers d'appels), ce qui
  dépassait la pile de 1 Mo de Windows et fermait l'application sans message.
  Elles sont réécrites de façon itérative (mêmes résultats pour une même
  graine) et la pile de l'exécutable Windows est portée à 16 Mo
- **Manuel d'aide inaccessible sous Windows** : l'URL des pages était
  construite avec `"file://" + chemin`, si bien que la lettre de lecteur
  (`C:`) était lue comme un nom d'hôte réseau (« chemin réseau introuvable »).
  Corrigé avec `QUrl::fromLocalFile()` / `toLocalFile()` (`helpmanual.cpp`) ;
  correctif à valider sous Windows
- **Affichage incohérent** de la durée/position dans l'aperçu musical
  (`Tools > Listen to Music`) quand la vitesse de lecture n'est pas 100%
- **Conditionnelle de compilation multiplateforme** jamais finalisée par
  l'auteur d'origine (préfixe/suffixe de bibliothèques dynamiques codé en
  dur pour Linux) — corrigée sur la base de preuves tirées des binaires
  officiels Linux/Windows/Mac de la 0.2.3

Le détail complet de chaque correction (avec preuves, code avant/après,
méthode de diagnostic) est disponible dans l'historique du dépôt et dans
`UNIMPLEMENTED_FEATURES.md`.

### Compiler depuis les sources

#### Linux

Dépendances (exemple pour Ubuntu/Debian ; le script `install_deps.sh`
fournit les paquets ci-dessous) :
```sh
sudo apt install build-essential pkg-config qt6-base-dev qmake6 \
                  qt6-tools-dev qt6-tools-dev-tools qt6-l10n-tools \
                  libsdl2-dev libsdl2-mixer-dev
```

Compilation :
```sh
cd openrpgmaker2k3-0.2.5-source
qmake6 OpenRPGMaker2K3.pro
make
```
L'exécutable `OpenRPGMaker2K3` est généré à la racine du projet. Le build
produit aussi `OpenRPGMaker2K3Engine`.

#### Moteur de jeu (base)

Lancer le moteur avec un projet :
```sh
./OpenRPGMaker2K3Engine /chemin/du/projet
```
Les flèches déplacent le marqueur, **Tab** change de carte, **Espace** ou
**Entrée** fait avancer les messages et active les événements `actionKey`,
et **Échap** quitte. Pour valider un projet sans ouvrir de fenêtre :
```sh
QT_QPA_PLATFORM=offscreen ./OpenRPGMaker2K3Engine --check /chemin/du/projet
```
Pour créer un dossier de jeu exporté, utiliser **Project > Create Game Disk**
et choisir un dossier vide. Le dossier contient `project/`, `data/`, le
moteur et les lanceurs `run.sh` / `run.bat`.

#### Windows

Voir le guide dédié **`BUILD_WINDOWS.md`**, fourni avec ce dépôt, qui
détaille pas à pas l'installation des outils et la compilation.

#### macOS

```sh
brew install qt6 sdl2 sdl2_mixer
cd openrpgmaker2k3-0.2.5-source
qmake6 OpenRPGMaker2K3.pro
make
```
Un exécutable macOS n'a pas pu être produit ni testé par ce fork (aucun
Mac disponible pour la maintenance) — la conditionnelle de compilation a
été préparée sur la base de preuves tirées du binaire Mac officiel
d'origine, mais reste **non testée en conditions réelles**. Les retours
de compilation sur Mac sont les bienvenus via une issue GitHub.

### Feuille de route

Ce qui suit recense tout ce qui reste non implémenté ou incomplet,
découvert au fil des tests et qui sera rajouté au fil des mises à jour à
venir :

- **Moteur de jeu** (`src/engine`) : la base de rendu, de déplacement, de
  collision mono-couche et de messages d'événements de base est disponible.
  Restent à implémenter les préconditions et commandes avancées, les
  déclencheurs de contact, les sprites/déplacements des événements, la
  priorité des couches multiples, les combats, les menus, l'audio, la
  sauvegarde/chargement et les packages binaires autonomes.
- **Menu Project > Create Game Disk** : l'export est disponible ; la
  validation Windows et les packages binaires autonomes Linux/macOS restent
  à tester/produire.
- **Import externe** : les images illisibles ou de dimensions incorrectes
  sont désormais signalées par un message d'erreur. La traduction des
  messages reste à faire.
- **Fonctionnalités des générations RPG Maker plus récentes** (VX, VX
  Ace, MV, MZ) : création de 2 projets basés sur ce fork et visant à
  reproduire les fonctionnalités des générations plus récentes de RPG
  Maker. Piste lointaine, non engagée.
- **Manuel d'aide (Help Manual)** : les onglets implémentés de la Database,
  y compris Monster Groups, sont documentés. Reste à rédiger ou compléter :
  les tutoriels (la page « General Tutorials » n'est qu'un espace réservé).
  Les nouvelles pages sont rédigées en anglais et en français.
- **Traduction française de l'interface** + sélecteur de langue : l'infrastructure
  Qt est en place et les premiers lots sont livrés (moteur, fenêtre principale
  et les 18 onglets de la Database, Create/Open Project, Loading, Game Disk et About, 1062 messages). Le menu **Language** permet
  de choisir FR/EN ; les autres fenêtres, dialogues et littéraux codés en dur
  restent à traduire par lots.

---

## 🇬🇧 English

### What is this?

[Open RPG Maker](https://sourceforge.net/projects/openrpgmaker/) is a
free and open-source RPG editor created by **Justin "Tuxinator" Davis**,
reproducing the features of the RPG Maker 2000/2003 editors. The
original project's last release (0.2.3) dates back to 2014 and no longer
built or ran on modern Linux systems (Qt4 is no longer available in
current distribution repositories), nor did its original audio backend
(FMOD, proprietary).

This fork fixes these issues so that anyone can keep running, testing,
and improving this software. It is now called **Open RPG Maker 2K3**; its
version numbering (0.2.5) is its own and independent of the original
project's, whose last version is 0.2.3.

### Attribution and license

This project remains under the **GNU General Public License** (GPLv2 or
later, as published by the original author). All credit for the original
design work belongs to **Justin "Tuxinator" Davis** (tuxdavis@gmail.com)
and the contributors who took part in creating all the visuals and
graphics: krkrbs420, Andrés Montalvo aka Ingfrith, and Gambit. Open RPG Maker 2K3 is the new name given to this fork. This fork
is neither endorsed nor supervised by the original author — it is a
community maintenance effort, published in the same spirit of sharing as
the original project.

### History of corrections made by this fork

**Qt6 port**
- Migrated `QRegExp` to `QRegularExpression` and the associated validators
- Replaced QtWebKit with `QTextBrowser` for the help manual
- Fixed the `qmake6` build and UI header/plugin paths

**Rename to Open RPG Maker 2K3 (version 0.2.5)**
- Display name "Open RPG Maker 2K3" (windows, menus, messages, help
  manual) and version 0.2.5
- Executable `OpenRPGMaker2K3`, project file `OpenRPGMaker2K3.pro` and
  archives `openrpgmaker2k3-0.2.5-…`
- User folder `~/.OpenRPGMaker` renamed to `~/.OpenRPGMaker2K3`, with an
  **automatic migration** at first launch (the folder is renamed if it
  exists and the new one does not exist yet); on Windows, the folder is in
  the user profile
- XML identifiers (for example `openrpgmaker-commonevent`) and the
  `.orpgmresource` extension are **unchanged**, so that existing projects
  stay readable
- Original author mentions, GPL license and credits kept; splash screen
  modified (see "Credits")
- **Migration fixed**: the paths saved in `config.xml` (projects folder,
  last opened project) still pointed to the old folder, which made the old
  projects impossible to find and made new ones be created in the wrong
  place. They are now converted to `.OpenRPGMaker2K3`; if a project folder
  is chosen instead of the folder that contains the projects, its parent
  folder is used
- The folder choice windows (open or create a project) now open in the
  projects folder, and the "Project Path" field is updated after browsing
- Help manual: two index entries without a leading "/" (`Terrain::GridDepth`
  and `MapSprites`) fixed; the "Using the World Map Generator" page was
  written (it was empty)
- `openrpgmaker.ico` icon embedded in the Windows executable (`RC_ICONS`)
- Logo of the "About" window: "Open RPG Maker 2K3"

**Qt4 → Qt5 port**
- Missing Qt modules (`webkitwidgets`, `widgets`, `printsupport`) added to
  the `.pro` files
- `QHeaderView::setResizeMode` renamed to `setSectionResizeMode` (17
  files)
- Explicit Qt includes added where Qt4 included them implicitly
  (`QRegExpValidator`, `QMimeData`, `QDrag`)
- Obsolete Qt4 plugin system (`Q_EXPORT_PLUGIN2`) migrated to the Qt5
  system (`Q_PLUGIN_METADATA`) across the 7 import plugins

**Replaced the proprietary FMOD audio engine with SDL2_mixer (zlib
license)**
- New `AudioManager` fully rewritten on top of SDL2/SDL2_mixer, with the
  exact same public interface as the original (no caller code changed)
- The `fmodex/` directory (proprietary library and headers) has been
  entirely removed from the repository
- `run.sh` cleaned up: it no longer references `fmodex/lib` and can be
  launched from any directory
- `install_fmod.sh` (obsolete, copied the removed FMOD library) replaced by
  `install_deps.sh`, which installs the Debian/Ubuntu dependencies

**Features implemented by this fork**
- **Database > Common Events** (never implemented by the original
  author): data model (name, trigger, switch, commands), a complete tab
  and a dedicated command browser. The 10 commands that need a map use the
  map selected in the editor as a reference map, and are greyed out when
  no valid map exists. The initial engine does not yet execute Common Events,
  so their trigger and switch have no runtime effect. Basic map event messages
  are supported. Details and limits: `UNIMPLEMENTED_FEATURES.md`.
- **Database > Monster Groups** (never implemented by the original author):
  group management, alignment, per-terrain habitat, and monster layout,
  saved with the project.
- **Game engine — Qt6 base, single-layer collisions and event messages**: XML
  map and event loading, tile rendering, keyboard movement with directional
  passability on the main layer of single-layer maps, and map switching.
  `onLoadEvent`, `autoStart` and `actionKey` events display the text of
  `displayMessage` commands. **Game > Test Play** launches the engine with
  the current project; event preconditions, sprites and movement, other
  commands, battles, multi-layer priority, audio, and save/load remain to be
  implemented.
- **Project > Create Game Disk**: exports the project with the engine,
  resources, and launchers into an empty destination folder.

**Bugs fixed (found through extensive functional testing)**
- **Memory corruption crash** when importing an RM2K3 tileset
  (`importrm2k3tileset.cpp`): a 32-iteration loop writing past the bounds
  of a 24-slot array (`NUM_PHASES`), corrupting the heap
- **UI desync** in the "Items" database: after closing and reopening the
  dialog, the displayed panel no longer matched the selected item's type
  (incorrect reliance on a Qt signal that doesn't always fire)
- **Crash** when opening the "Classes" database tab: the same 32-vs-24
  loop bug as the tileset importer, in a different file
  (`database_classes.cpp`, 6 occurrences)
- **Silent failure** of the "Monster" importer on truecolor images: a
  call to `QImage::pixelIndex()` without checking that the source image
  is actually in palette mode
- **RM2K3 imports**: unreadable images or images with incorrect dimensions
  are now rejected with an explicit error message, instead of failing
  silently or accessing invalid data.
- **Qt 6 preparation**: the 184 deprecated-API warnings of Qt 5.15
  (`QString::SkipEmptyParts`, `split()`, `QFlags` initialized with `0`,
  `QLineF::intersect`, `resetMatrix`, `QList::swap`, `QDir::operator=`) are
  removed with their modern equivalents (`Qt::SkipEmptyParts`,
  `QGraphicsItem::GraphicsItemFlags()`, `intersects`, `resetTransform`,
  `swapItemsAt`, `setPath`), with identical behavior. **Qt 6 is now the
  project's target version**
- Windows compiler warnings: three missing `break` statements added in
  `clipboard.cpp`, and `MenuTableItem::getItemNode()` (unfinished class) now
  returns a valid XML node instead of returning nothing
- **Crash of the random map generators** (World Map, Dungeon-Like Structure
  and Maze): three functions (`createContinent`, `fillArea` and
  `generateMaze`) were recursive with a depth proportional to the map size
  (up to tens of thousands of calls), which exceeded the 1 MB Windows stack
  and closed the application without any message. They were rewritten
  iteratively (same results for a given seed) and the stack of the Windows
  executable was raised to 16 MB
- **Help manual unreachable on Windows**: page URLs were built as
  `"file://" + path`, so the drive letter (`C:`) was read as a network host
  name ("network path not found"). Fixed with `QUrl::fromLocalFile()` /
  `toLocalFile()` (`helpmanual.cpp`); fix still to be validated on Windows
- **Inconsistent duration/position display** in the music preview
  (`Tools > Listen to Music`) when playback speed isn't 100%
- **Cross-platform build conditional** never finished by the original
  author (dynamic library prefix/suffix hardcoded for Linux) — fixed
  based on evidence extracted from the official 0.2.3 Linux/Windows/Mac
  binaries

Full details of each fix (with evidence, before/after code, diagnostic
method) are available in the repository history and in
`UNIMPLEMENTED_FEATURES.md`.

### Building from source

#### Linux

Dependencies (Ubuntu/Debian example; the `install_deps.sh` script
installs the packages below):
```sh
sudo apt install build-essential pkg-config qt6-base-dev qmake6 \
                  qt6-tools-dev qt6-tools-dev-tools qt6-l10n-tools \
                  libsdl2-dev libsdl2-mixer-dev
```

Build:
```sh
cd openrpgmaker2k3-0.2.5-source
qmake6 OpenRPGMaker2K3.pro
make
```
The `OpenRPGMaker2K3` executable is produced at the project root. The build
also produces `OpenRPGMaker2K3Engine`.

#### Game engine (initial base)

Run the engine with a project:
```sh
./OpenRPGMaker2K3Engine /path/to/project
```
Arrow keys move the marker, **Tab** switches maps, **Space** or **Enter**
advances messages and activates `actionKey` events, and **Escape** quits.
To validate a project without opening a window:
```sh
QT_QPA_PLATFORM=offscreen ./OpenRPGMaker2K3Engine --check /path/to/project
```
To create an exported game folder, choose **Project > Create Game Disk** and
select an empty folder. It contains `project/`, `data/`, the engine, and the
`run.sh` / `run.bat` launchers.

#### Windows

See the dedicated **`BUILD_WINDOWS.md`** guide included in this
repository, which walks through tool installation and compilation step
by step.

#### macOS

```sh
brew install qt6 sdl2 sdl2_mixer
cd openrpgmaker2k3-0.2.5-source
qmake6 OpenRPGMaker2K3.pro
make
```
A macOS executable could not be produced or tested by this fork (no Mac
available for maintenance) — the build conditional was prepared based on
evidence from the official Mac binary, but remains **untested under real
conditions**. Build reports from macOS users are welcome via a GitHub
issue.

### Roadmap

The following tracks everything still unimplemented or incomplete,
discovered through testing, and will keep being added to as future
updates are made:

- **Game engine** (`src/engine`): the rendering, movement, single-layer
  collision and basic event-message base is available. Event preconditions
  and advanced commands, contact triggers, event sprites/movement,
  multi-layer priority, battles, menus, audio, save/load, and standalone
  binary packages remain to be implemented.
- **Project menu > Create Game Disk**: export is available; Windows
  validation and standalone Linux/macOS binary packages remain to be
  tested/produced.
- **External import**: unreadable images and incorrect dimensions now
  produce an error message. Message translation is still pending.
- **Features from newer RPG Maker generations** (VX, VX Ace, MV, MZ):
  creation of 2 projects based on this fork, aiming to reproduce the
  features of newer RPG Maker generations. A distant possibility, not
  currently pursued.
- **Help Manual**: the implemented Database tabs, including Monster Groups,
  are documented. Still to be written or completed: the tutorials (the
  "General Tutorials" page is only a placeholder). New pages are written in
  English and French.
- **French UI translation** + language selector: the Qt infrastructure and
  first batches are delivered (engine, main window, all 18 Database tabs,
  Create/Open Project, Loading, Game Disk and About, 1062 messages). The **Language** menu selects FR/EN; other windows, dialogs
  and hard-coded literals remain to be translated in batches.

---

## Crédits / Credits

- **Auteur d'origine / Original author :** Justin "Tuxinator" Davis
- **Graphismes / Graphics :** krkrbs420, Andrés Montalvo (Ingfrith),
  Gambit
- **Icônes / Icons :** thème CrystalSVG de KDE / KDE's CrystalSVG icon
  theme
- **Fork Qt6/SDL2 :** voir l'historique Git / see Git history
- **Corrections initiales du fork / Initial fork fixes :** Claude (Anthropic)
- **Maintenance et fonctionnalités récentes / Recent maintenance and
  features :** Vibe Code (Mistral AI) et contributeurs du fork

- **Image de lancement / Splash screen :** voir ci-dessous / see below

**Image de lancement (`src/editor/images/splashScreen.png`)** : l'image
d'origine provient du projet Open RPG Maker de Justin « Tuxinator » Davis
(GPL) ; son illustratrice ou illustrateur n'est pas nommé dans les fichiers
du projet. La version fournie ici a été modifiée par Claude (Anthropic)
pour ce fork : le numéro de version est passé à « 0.2.5 » et une plaque de
bois « 2K3 », générée par programmation, a été ajoutée. Le lettrage « Open
RPG Maker », les personnages et le dragon sont ceux de l'image d'origine,
non modifiés.

**Splash screen (`src/editor/images/splashScreen.png`)**: the original
image comes from Justin "Tuxinator" Davis's Open RPG Maker project (GPL);
its illustrator is not named in the project files. The version provided
here was modified by Claude (Anthropic) for this fork: the version number
was changed to "0.2.5" and a programmatically generated wooden "2K3" plaque
was added. The "Open RPG Maker" lettering, the characters and the dragon
are those of the original image, unmodified.

Licence / License : **GNU GPL v2 or later** — voir `COPYING`.
