# Open RPG Maker 2K3 — Fork Qt6/SDL2 (non-officiel) / Unofficial Qt6/SDL2 Fork

> 🇫🇷 Fork **non-officiel** d'Open RPG Maker 0.2.3, remis à jour pour les
> systèmes modernes sous le nom **Open RPG Maker 2K3**, version **0.5.0**.
> Ce fork n'est pas affilié à l'auteur d'origine.
>
> 🇬🇧 **Unofficial** fork of Open RPG Maker 0.2.3, updated for modern
> systems as **Open RPG Maker 2K3**, version **0.5.0**. It is not affiliated
> with the original author.

---

## 🇫🇷 Français

### Qu'est-ce que c'est ?

[Open RPG Maker](https://sourceforge.net/projects/openrpgmaker/) est un
éditeur de jeux de rôle gratuit et open source créé par **Justin
"Tuxinator" Davis**, inspiré des éditeurs RPG Maker 2000/2003. La dernière
version du projet d'origine (0.2.3, 2014) ne compilait plus avec les
systèmes Linux modernes (Qt4 a disparu des dépôts récents) et utilisait le
moteur audio propriétaire FMOD.

Ce fork modernise le portage vers **Qt6**, remplace FMOD par **SDL2_mixer**,
ajoute un moteur de jeu initial, complète plusieurs éditeurs de la base de
données et livre une interface entièrement traduite en français et en
anglais. Son numéro de version (**0.5.0**) est indépendant de celui du
projet d'origine.

### Attribution et licence

Le projet reste sous licence **GNU GPL v2 ou ultérieure**. Tout le mérite du
travail original revient à **Justin "Tuxinator" Davis**
(tuxdavis@gmail.com) et aux contributeurs des visuels : krkrbs420, Andrés
Montalvo alias Ingfrith et Gambit. Open RPG Maker 2K3 est le nouveau nom de
ce fork de maintenance communautaire, ni approuvé ni supervisé par l'auteur
d'origine.

### Téléchargements, compilation et releases

- Les binaires et packages sont publiés sur la page
  **[GitHub Releases](https://github.com/Squallgofsc/openrpgmaker2K3/releases)**.
- La compilation Linux, Windows et macOS est documentée dans
  **[BUILD.md](BUILD.md)**.
- La procédure répétable de changement de version et de publication est
  décrite dans **[RELEASES.md](RELEASES.md)**.
- La version courante est centralisée dans **`VERSION.pri`** ; l'écran de
  lancement est `src/editor/images/splashScreen.png`.

### Historique des corrections apportées par ce fork

#### Version 0.5.0 — version courante

- **Version centralisée et répétable** : `VERSION.pri` définit
  `PROJECT_VERSION = 0.5.0`; l'éditeur, le plugin d'import et les scripts de
  tests lisent cette valeur au lieu de la dupliquer. L'image
  `splashScreen.png` affiche maintenant **0.5.0**.
- **Traduction FR/EN complète de l'interface** : fenêtres, dialogues,
  descriptions d'événements, imports et messages dynamiques sont couverts
  par les catalogues `data/translations`. Le catalogue validé contient
  **4 923 messages, 200 contextes, 0 message inachevé**. Le menu **Language**
  permet de choisir FR/EN avec rétranslation à chaud, la préférence est
  persistée et `OPENRPGMAKER_LANGUAGE=fr|en` permet de forcer la langue pour
  les tests et exports.
- **Validation des traductions** : `tests/check_translations.py` vérifie
  l'extraction `lupdate`, l'absence de messages obsolètes ou inachevés, les
  placeholders et le HTML. Des tests UI EN/FR couvrent les principales
  fenêtres et sélecteurs.
- **Préservation technique** : les identifiants XML, `_backup`, `sfx`,
  `variable[%1]`, `tileset…`, `tile…` et les chemins de ressources restent
  inchangés. Les descriptions d'événements utilisent le contexte `Event`,
  `BrowseCommonEvents` est explicite et la connexion `ColorButton::colorChanged`
  a été corrigée.
- **Moteur de jeu initial Qt6** : chargement des cartes XML et de leurs
  événements, décodage des couches, rendu des tuiles, déplacement clavier
  avec passabilité directionnelle sur la couche principale des cartes à une
  couche, changement de carte et affichage séquentiel des messages
  `displayMessage` pour les événements `onLoadEvent`, `autoStart` et
  `actionKey`. **Game > Test Play** lance `OpenRPGMaker2K3Engine`; la
  validation sans interface est disponible avec `--check`.
- **Database > Common Events** : modèle de données complet (nom, déclencheur,
  interrupteur, commandes), lecture/écriture XML, onglet de gestion et
  navigateur de commandes. Les dix commandes dépendant d'une carte
  utilisent la carte sélectionnée comme carte de référence et sont grisées
  si elle est invalide, au lieu de faire planter leurs dialogues.
- **Database > Monster Groups** : création/suppression de groupes, nom,
  alignement manuel ou automatique, habitat par terrain et disposition des
  monstres (monstre, X, Y), sauvegardés dans le projet. Les constructeurs de
  copie, les accès aux positions/habitats et la convention XML de l'habitat
  ont été corrigés.
- **Project > Create Game Disk** : export du projet dans un dossier vide avec
  `project/`, `data/`, le moteur, les lanceurs `run.sh`/`run.bat` et un
  `README.txt`. L'export Linux a été validé avec `--check`; une destination
  non vide est refusée.
- **Imports RM2K3** : les images illisibles ou aux dimensions incorrectes
  sont rejetées avec un message explicite indiquant les dimensions attendues
  et obtenues. Le cas `QImage::pixelIndex()` des images Monster en vraie
  couleur est protégé; Battle Animation refuse les dimensions nulles ou non
  multiples de 96 pixels.
- **Aperçu musical** : la durée et la position ne sont plus divisées par la
  vitesse demandée alors que SDL2_mixer ne rééchantillonne pas la musique en
  temps réel. L'affichage utilise les valeurs réellement retournées par
  `AudioManager`, y compris après un double calcul erroné de position.
- **Générateurs de cartes aléatoires** : les récursions excessives de
  `createContinent`, `fillArea` et `generateMaze`, qui faisait planter
  Windows à taille de carte maximale, ont été réécrites itérativement avec
  des résultats identiques pour une même graine. La pile Windows est portée
  à 16 Mo.
- **Compilation multiplateforme** : les préfixes/suffixes des plugins sont
  maintenant conditionnels (`lib/.so`,vide/`.dll`, `lib/.dylib`), sur la
  base des binaires officiels 0.2.3 et non d'une supposition : les preuves
  étaient `libimportrm2k3background.so` sous Linux,
  `importrm2k3background.dll` sous Windows et `libfmodex.dylib` sous macOS.
  Les dossiers d'imports du build Mac officiel étaient vides. Les builds CI
  Linux, Windows et macOS ont été corrigés pour Qt6, SDL2 et SDL2_mixer.
- **Manuel d'aide** : l'URL Windows était construite avec `"file://" + chemin`,
  ce qui transformait `C:` en hôte réseau. Le correctif utilise
  `QUrl::fromLocalFile()`/`toLocalFile()`. Les pages des onglets de Database
  implémentés, dont Common Events et Monster Groups, sont rédigées en
  français et en anglais.
- **Tests automatisés** : suites de non-régression pour les générateurs de
  cartes, les imports/XML, le moteur, l'UI EN/FR et les sanitizers
  ASan/UBSan.
- **Documentation et releases** : README et l'ancien document des
  fonctionnalités non implémentées ont été fusionnés dans ce fichier; le guide
  Windows est devenu le guide multiplateforme `BUILD.md`; un workflow de
  release publie les packages
  Linux, Windows et macOS sur GitHub Releases à chaque tag de version.

#### Version 0.2.5 — renommage et migration

- Nom d'affichage « Open RPG Maker 2K3 » (fenêtres, menus, messages, manuel)
  et version 0.2.5; exécutable `OpenRPGMaker2K3`, projet
  `OpenRPGMaker2K3.pro` et archives du fork.
- Dossier utilisateur `~/.OpenRPGMaker` renommé en `~/.OpenRPGMaker2K3`, avec
  migration automatique au premier lancement. Sous Windows, le dossier est
  celui du profil utilisateur.
- Identifiants XML (par exemple `openrpgmaker-commonevent`) et extension
  `.orpgmresource` **inchangés** pour préserver la lecture des projets.
- Mentions de l'auteur d'origine, licence GPL et crédits conservés; icône
  `openrpgmaker.ico` intégrée à l'exécutable Windows (`RC_ICONS`).
- **Migration corrigée** : les chemins de `config.xml` (dossier des projets,
  dernier projet) pointaient encore vers l'ancien dossier. Ils sont convertis
  vers `.OpenRPGMaker2K3`; si un dossier de projet est choisi à la place du
  dossier parent, ce parent est utilisé.
- Les fenêtres de choix de dossier s'ouvrent dans le dossier des projets et
  le champ « Project Path » est mis à jour après un parcours.
- Manuel d'aide : deux entrées d'index sans `/` initial (`Terrain::GridDepth`,
  `MapSprites`) corrigées; la page « Using the World Map Generator », vide,
  a été rédigée; logo de la boîte « À propos » mis à jour.

#### Portages et moteur audio antérieurs

- **Qt6** : migration de `QRegExp` vers `QRegularExpression`, remplacement de
  QtWebKit par `QTextBrowser`, build `qmake6` et chemins des en-têtes UI/plugins
  corrigés. Les 184 avertissements d'API dépréciée de Qt 5.15 ont été supprimés
  avec des équivalents modernes à comportement identique.
- **Qt4 → Qt5** : modules manquants ajoutés, `setResizeMode` remplacé par
  `setSectionResizeMode`, includes Qt explicites et migration des 7 plugins
  de `Q_EXPORT_PLUGIN2` vers `Q_PLUGIN_METADATA`.
- **FMOD → SDL2_mixer** : `AudioManager` réécrit sur SDL2/SDL2_mixer avec la
  même interface publique; dossier propriétaire `fmodex/` retiré;
  `install_fmod.sh` remplacé par `install_deps.sh`; `run.sh` nettoyé.
- **Corrections de robustesse** : crash mémoire du tileset RM2K3 (boucle de 32
  itérations sur un tableau de 24 cases), crash des onglets Classes avec le
  même bug, désynchronisation du panneau Items, `break` manquants dans
  `clipboard.cpp`, et `MenuTableItem::getItemNode()` qui ne renvoyait rien.

### Feuille de route

Cette section reprend tout ce qui reste à implémenter, à terminer ou à
valider. Les éléments déjà livrés sont dans l'historique ci-dessus.

#### Moteur de jeu (`src/engine`)

- Préconditions et pages suivantes des événements; déclencheurs de contact.
- Sprites et déplacements des événements; commandes d'événement avancées.
- Priorité des couches multiples et cas « Star »; rendu des tuiles
  automatiques et animées aligné sur l'éditeur.
- Exécution des **Common Events** : leurs déclencheurs et interrupteurs sont
  enregistrés mais n'ont pas encore d'effet à l'exécution. Les ID d'événement
  sont résolus sur la carte active alors que l'éditeur utilise la carte de
  référence; privilégier « le héros » ou « cet événement ».
- Combats et exécution des groupes de monstres; menus; audio du moteur;
  sauvegarde/chargement.
- Packages binaires autonomes pour les jeux exportés avec Create Game Disk.

#### Base de données et éditeur

- **Common Events** : valider les six commandes dépendant d'une carte encore
  seulement ouvertes/annulées (Show Layer, Store Event ID, Move Event, Flash
  Sprite, Pan Screen, Show Battle Animation), les 11 types de condition au-
  delà de « Variable », la suppression de la carte avec la Database ouverte et
  « Call Common Event ». L'incohérence préexistante `eventID="0"`/`"-1"` pour
  « This Event » reste à harmoniser.
- **Monster Groups** : l'événement de bataille du groupe reste un objet vide
  non éditable.
- **Conditions** : aperçu d'animation non implémenté (`animateSprite()` et
  `loadAnimationImage()` sont des TODO).
- **Characters** : bouton « Apply » de la classe inopérant; boutons
  « Configure » de A.I. et Battle Event non implémentés.
- **Skills** : « Animation > Set », « Play Preview » et son bouton outil non
  implémentés.
- **Items** : « Animation > Set » de l'arme; rechargement des
  `animationSettings`; éditeur Event pour les objets de type Event;
  comportement de l'interrupteur des objets Switch à vérifier.
- **Monsters** : boutons « Configure » de Battle Event et A.I. non
  implémentés.
- **System** : « Intro Screens > Configure » appelle une fonction vide;
  « Button Mapping > Configure » affiche seulement un message « Coming Soon ».
- **Screen Layouts** : éditeur Battle Layout absent; récupération de
  l'image de carte/combat pour les objets Image de menu non implémentée.
- **MenuTableItem** : classe inachevée (constructeurs vides, XML non relu);
  aucun code ne crée actuellement ces objets.
- **Intro screens et battle events** : fonctions à moitié écrites dans
  `projectdata_introscreen.cpp`, `configureintroscreens.cpp` et
  `projectdata_battleevent.cpp`, à examiner en détail.
- **Aperçu musical** : le curseur Play Speed peut encore être réglé alors que
  la musique streamée n'est pas rééchantillonnée; il faut soit le griser, soit
  implémenter la vitesse réelle.

#### Cartes aléatoires

- Les types **Mountain-Like Structure**, **Town** et **Building** sont listés
  mais leurs générateurs sont commentés avec des TODO; leurs boutons de
  réglages annoncent que le générateur n'est pas terminé. Les fichiers
  Mountain et Town n'ont pas de fenêtre de réglages et ne sont pas compilés.
- Les types Dungeon-Like Structure, Cavern, World Map et Maze sont
  implémentés; seuls certains parcours ont été testés dans l'interface.

#### Manuel d'aide

- Rédiger/compléter les tutoriels; « General Tutorials »
  (`generaltutorials.html`) est encore un espace réservé.
- Valider le correctif d'URL du manuel sous Windows avec un package Windows.

#### Packages et validation multiplateforme

- Produire et tester les packages Linux, Windows et macOS à chaque release via
  GitHub Actions et les déposer sur GitHub Releases.
- Valider la présentation française sur Windows et macOS avec ces packages.
- Valider Create Game Disk et `windeployqt6` sous Windows; fournir des
  packages autonomes pour les jeux exportés Linux/macOS si souhaité.

#### Pistes lointaines

- Nouvelles générations RPG Maker (VX, VX Ace, MV, MZ) : piste non engagée.
  L'architecture RM2K/2K3 (tuiles 16×16, rectangles d'import codés en dur,
  `NUM_PHASES=24`, absence de moteur de script) diffère profondément des
  versions suivantes (tuiles 32×32/48×48, Ruby puis JavaScript). La
  recommandation est de créer deux projets distincts plutôt qu'une refonte
  unique : un pour VX/VX Ace, un pour MV/MZ, en réutilisant le pipeline de
  build et SDL2_mixer.

### Compiler et tester

Les instructions détaillées pour **Linux**, **Windows (MSYS2 UCRT64)** et
**macOS (Homebrew)**, ainsi que la création des packages, sont dans
**[BUILD.md](BUILD.md)**. Le processus de version et de release est dans
**[RELEASES.md](RELEASES.md)**.

Usage rapide du moteur après compilation :

```sh
./OpenRPGMaker2K3Engine /chemin/du/projet
QT_QPA_PLATFORM=offscreen ./OpenRPGMaker2K3Engine --check /chemin/du/projet
```

Flèches : déplacement; **Tab** : changement de carte; **Espace/Entrée** :
messages et événements `actionKey`; **Échap** : quitter.

---

## 🇬🇧 English

### What is this?

[Open RPG Maker](https://sourceforge.net/projects/openrpgmaker/) is a free
and open-source RPG editor created by **Justin "Tuxinator" Davis**, inspired
by the RPG Maker 2000/2003 editors. The original project's last release
(0.2.3, 2014) no longer built on modern Linux systems (Qt4 is absent from
current repositories) and used the proprietary FMOD audio engine.

This fork modernizes the port to **Qt6**, replaces FMOD with
**SDL2_mixer**, adds an initial game engine, completes several database
editors, and provides a fully translated English/French interface. Its
version numbering (**0.5.0**) is independent of the original project.

### Attribution and license

This project remains under the **GNU GPL v2 or later** license. All credit
for the original work belongs to **Justin "Tuxinator" Davis**
(tuxdavis@gmail.com) and the graphics contributors: krkrbs420, Andrés
Montalvo aka Ingfrith, and Gambit. Open RPG Maker 2K3 is the new name of this
community maintenance fork; it is neither endorsed nor supervised by the
original author.

### Downloads, building and releases

- Binaries and packages are published on the
  **[GitHub Releases](https://github.com/Squallgofsc/openrpgmaker2K3/releases)** page.
- Linux, Windows and macOS build instructions are in **[BUILD.md](BUILD.md)**.
- The repeatable version-change and release procedure is in
  **[RELEASES.md](RELEASES.md)**.
- The current version is centralized in **`VERSION.pri`**; the splash screen
  is `src/editor/images/splashScreen.png`.

### History of corrections made by this fork

#### Version 0.5.0 — current version

- **Centralized, repeatable versioning**: `VERSION.pri` defines
  `PROJECT_VERSION = 0.5.0`; the editor, importer plugin and test scripts read
  it instead of duplicating it. `splashScreen.png` now displays **0.5.0**.
- **Complete FR/EN UI translation**: windows, dialogs, event descriptions,
  importers and dynamic messages are covered by `data/translations`. The
  validated catalog contains **4,923 messages, 200 contexts, 0 unfinished**.
  The **Language** menu switches FR/EN with live retranslation, the preference
  is persisted, and `OPENRPGMAKER_LANGUAGE=fr|en` forces a language for tests
  and exports.
- **Translation validation**: `tests/check_translations.py` checks `lupdate`
  extraction, obsolete/unfinished messages, placeholders and HTML. EN/FR UI
  tests cover the main windows and selectors.
- **Technical preservation**: XML identifiers, `_backup`, `sfx`,
  `variable[%1]`, `tileset…`, `tile…` and resource paths remain unchanged.
  Event descriptions use the `Event` context, `BrowseCommonEvents` is explicit,
  and the `ColorButton::colorChanged` connection was fixed.
- **Initial Qt6 game engine**: XML map/event loading, layer decoding, tile
  rendering, keyboard movement with directional passability on the main layer
  of single-layer maps, map switching, and sequential `displayMessage` text
  for `onLoadEvent`, `autoStart` and `actionKey` events. **Game > Test Play**
  launches `OpenRPGMaker2K3Engine`; `--check` validates a project without a
  window.
- **Database > Common Events**: complete data model (name, trigger, switch,
  commands), XML load/save, management tab and command browser. The ten
  map-dependent commands use the selected map as reference and are greyed out
  when it is invalid instead of crashing their dialogs.
- **Database > Monster Groups**: create/delete groups, name, manual or
  automatic alignment, per-terrain habitat and monster layout (monster, X,
  Y), saved with the project. Copy constructors, position/habitat bounds
  checks and the XML habitat convention were fixed.
- **Project > Create Game Disk**: exports into an empty folder with
  `project/`, `data/`, the engine, `run.sh`/`run.bat` launchers and a
  `README.txt`. Linux export was validated with `--check`; non-empty
  destinations are refused.
- **RM2K3 imports**: unreadable images or incorrect dimensions are rejected
  with an explicit message showing expected and actual dimensions. The
  truecolor Monster `QImage::pixelIndex()` case is guarded; Battle Animation
  rejects zero or non-96-pixel-multiple dimensions.
- **Music preview**: duration and position are no longer divided by the
  requested speed when SDL2_mixer does not resample streamed music in real
  time. The display uses the real values returned by `AudioManager`, including
  after a double-division position bug.
- **Random map generators**: excessive recursion in `createContinent`,
  `fillArea` and `generateMaze`, which crashed Windows at maximum map sizes,
  was rewritten iteratively with identical results for a given seed. The
  Windows stack is now 16 MB.
- **Cross-platform build**: plugin prefixes/suffixes are now conditional
  (`lib`/`.so`, empty/`.dll`, `lib`/`.dylib`), based on evidence from the
  official 0.2.3 binaries rather than guesses: the evidence was
  `libimportrm2k3background.so` on Linux, `importrm2k3background.dll` on
  Windows and `libfmodex.dylib` on macOS. The official Mac build's importer
  folders were empty. Linux, Windows and macOS CI builds were fixed for Qt6,
  SDL2 and SDL2_mixer.
- **Help manual**: Windows URLs were built as `"file://" + path`, turning
  `C:` into a network host. The fix uses `QUrl::fromLocalFile()`/`toLocalFile()`.
  Pages for implemented Database tabs, including Common Events and Monster
  Groups, are written in French and English.
- **Automated tests**: regression suites for random maps, importers/XML,
  engine, EN/FR UI and ASan/UBSan sanitizers.
- **Documentation and releases**: README and the former unimplemented-features
  document were merged here; the Windows guide became the multiplatform
  `BUILD.md`; a release workflow publishes Linux, Windows and macOS packages
  to GitHub
  Releases for every version tag.

#### Version 0.2.5 — rename and migration

- Display name "Open RPG Maker 2K3" (windows, menus, messages, manual) and
  version 0.2.5; executable `OpenRPGMaker2K3`, project
  `OpenRPGMaker2K3.pro` and fork archives.
- User folder `~/.OpenRPGMaker` renamed to `~/.OpenRPGMaker2K3`, with
  automatic migration at first launch. On Windows, the folder is in the user
  profile.
- XML identifiers (for example `openrpgmaker-commonevent`) and the
  `.orpgmresource` extension are **unchanged** so existing projects remain
  readable.
- Original author mentions, GPL license and credits kept; `openrpgmaker.ico`
  embedded in the Windows executable (`RC_ICONS`).
- **Migration fixed**: paths in `config.xml` (projects folder, last project)
  still pointed to the old folder. They are converted to `.OpenRPGMaker2K3`;
  if a project folder is chosen instead of its parent, the parent is used.
- Folder choosers open in the projects folder and "Project Path" is updated
  after browsing.
- Help manual: two index entries without a leading `/` (`Terrain::GridDepth`,
  `MapSprites`) fixed; the empty "Using the World Map Generator" page was
  written; the About dialog logo was updated.

#### Earlier ports and audio engine

- **Qt6**: `QRegExp` migrated to `QRegularExpression`, QtWebKit replaced by
  `QTextBrowser`, `qmake6` build and UI/plugin paths fixed. The 184 Qt 5.15
  deprecated-API warnings were removed with modern, behavior-equivalent APIs.
- **Qt4 → Qt5**: missing modules added, `setResizeMode` replaced by
  `setSectionResizeMode`, explicit Qt includes, and all 7 import plugins
  migrated from `Q_EXPORT_PLUGIN2` to `Q_PLUGIN_METADATA`.
- **FMOD → SDL2_mixer**: `AudioManager` rewritten on SDL2/SDL2_mixer with the
  same public interface; proprietary `fmodex/` removed;
  `install_fmod.sh` replaced by `install_deps.sh`; `run.sh` cleaned up.
- **Robustness fixes**: RM2K3 tileset heap corruption (32-iteration loop over
  a 24-slot array), the same Classes-tab crash, Items panel desynchronization,
  missing `break` statements in `clipboard.cpp`, and
  `MenuTableItem::getItemNode()` returning nothing.

### Roadmap

This section lists everything still to implement, finish or validate. Delivered
work is in the history above.

#### Game engine (`src/engine`)

- Event preconditions and subsequent pages; contact triggers.
- Event sprites/movement and advanced event commands.
- Multi-layer priority and the "Star" case; automatic/animated tile rendering
  aligned with the editor.
- **Common Events execution**: triggers and switches are saved but have no
  runtime effect yet. Event IDs are resolved on the active map while the editor
  uses the reference map; prefer "the hero" or "this event".
- Battles and monster-group execution; menus; engine audio; save/load.
- Standalone binary packages for games exported with Create Game Disk.

#### Database and editor

- **Common Events**: validate the six map-dependent commands only opened and
  cancelled (Show Layer, Store Event ID, Move Event, Flash Sprite, Pan Screen,
  Show Battle Animation), all 11 condition types beyond "Variable", deleting
  the map while the Database is open, and "Call Common Event". Harmonize the
  pre-existing `eventID="0"`/`"-1"` inconsistency for "This Event".
- **Monster Groups**: the group battle event remains an empty, non-editable
  object.
- **Conditions**: animation preview not implemented (`animateSprite()` and
  `loadAnimationImage()` are TODOs).
- **Characters**: class "Apply" button does nothing; A.I. and Battle Event
  "Configure" buttons are unimplemented.
- **Skills**: "Animation > Set", "Play Preview" and its tool button are
  unimplemented.
- **Items**: weapon "Animation > Set"; `animationSettings` reload; Event
  editor for Event items; Switch item switch behavior needs verification.
- **Monsters**: Battle Event and A.I. "Configure" buttons are unimplemented.
- **System**: "Intro Screens > Configure" calls an empty function;
  "Button Mapping > Configure" only shows a "Coming Soon" message.
- **Screen Layouts**: Battle Layout editor is missing; map/battle image
  retrieval for menu Image objects is unimplemented.
- **MenuTableItem**: unfinished class (empty constructors, XML not read back);
  no code currently creates these objects.
- **Intro screens and battle events**: half-written functions in
  `projectdata_introscreen.cpp`, `configureintroscreens.cpp` and
  `projectdata_battleevent.cpp` need detailed review.
- **Music preview**: Play Speed can still be adjusted although streamed music
  is not resampled; disable the slider or implement real speed control.

#### Random maps

- **Mountain-Like Structure**, **Town** and **Building** are listed but their
  generators are commented out with TODOs; their settings buttons report that
  the generator is unfinished. Mountain and Town have no settings `.ui` and
  are not compiled.
- Dungeon-Like Structure, Cavern, World Map and Maze are implemented; only
  some paths have been tested in the UI.

#### Help manual

- Write/complete the tutorials; "General Tutorials"
  (`generaltutorials.html`) is still a placeholder.
- Validate the Windows URL fix with a Windows package.

#### Packages and cross-platform validation

- Produce and test Linux, Windows and macOS packages at every release through
  GitHub Actions and upload them to GitHub Releases.
- Validate the French layout on Windows and macOS with those packages.
- Validate Create Game Disk and `windeployqt6` on Windows; provide standalone
  packages for exported Linux/macOS games if desired.

#### Distant possibilities

- Newer RPG Maker generations (VX, VX Ace, MV, MZ): not pursued. The RM2K/2K3
  architecture (16×16 tiles, hardcoded import rectangles, `NUM_PHASES=24`, no
  scripting engine) differs deeply from later generations (32×32/48×48 tiles,
  Ruby then JavaScript). The recommendation is two distinct projects rather
  than one rewrite: one for VX/VX Ace and one for MV/MZ, reusing the build
  pipeline and SDL2_mixer.

### Building and testing

Detailed **Linux**, **Windows (MSYS2 UCRT64)** and **macOS (Homebrew)**
instructions, including package creation, are in **[BUILD.md](BUILD.md)**.
The version and release process is in **[RELEASES.md](RELEASES.md)**.

Quick engine usage after building:

```sh
./OpenRPGMaker2K3Engine /path/to/project
QT_QPA_PLATFORM=offscreen ./OpenRPGMaker2K3Engine --check /path/to/project
```

Arrow keys: move; **Tab**: switch map; **Space/Enter**: messages and
`actionKey` events; **Escape**: quit.

---

## Crédits / Credits

- **Auteur d'origine / Original author :** Justin "Tuxinator" Davis
- **Graphismes / Graphics :** krkrbs420, Andrés Montalvo (Ingfrith), Gambit
- **Icônes / Icons :** thème CrystalSVG de KDE / KDE's CrystalSVG icon theme
- **Fork Qt6/SDL2 :** voir l'historique Git / see Git history
- **Corrections initiales du fork / Initial fork fixes :** Claude (Anthropic)
- **Maintenance et fonctionnalités récentes / Recent maintenance and
  features :** Vibe Code (Mistral AI) et contributeurs du fork

**Image de lancement / Splash screen
(`src/editor/images/splashScreen.png`)** : l'image d'origine provient du
projet Open RPG Maker de Justin « Tuxinator » Davis (GPL); son illustrateur
n'est pas nommé dans les fichiers du projet. Elle a été modifiée pour ce fork
: plaque de bois « 2K3 » ajoutée par programmation et numéro de version
actualisé à **0.5.0** (initialement 0.2.5). Le lettrage « Open RPG Maker », les
personnages et le dragon sont ceux de l'image d'origine.

**Splash screen (`src/editor/images/splashScreen.png`)**: the original image
comes from Justin "Tuxinator" Davis's Open RPG Maker project (GPL); its
illustrator is not named in the project files. It was modified for this fork:
a programmatically generated wooden "2K3" plaque was added and the version
number was updated to **0.5.0** (initially 0.2.5). The "Open RPG Maker"
lettering, characters and dragon are from the original image.

Licence / License : **GNU GPL v2 or later** — see `COPYING`.
