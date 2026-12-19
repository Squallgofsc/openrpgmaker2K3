# Unimplemented features / Fonctionnalités non implémentées

> 🇫🇷 Document bilingue : version française ci-dessous, version anglaise à
> la suite. / 🇬🇧 Bilingual document: French version first, English
> version below.

---

## 🇫🇷 Français

### Fonctionnalités non implémentées ou incomplètes

Ce document recense tout ce qui, dans OpenRPGMaker 0.2.3, était prévu par
l'auteur d'origine mais n'a jamais été implémenté, ou qui reste inachevé.
Il est mis à jour à chaque nouvelle découverte au fil des tests fonctionnels
du fork, désormais nommé **Open RPG Maker 2K3** (version 0.2.5).

**Dernière mise à jour :** implémentation de Database > Monster Groups
(section 3), mise à jour du guide de compilation Windows Qt6, après
l'implémentation de Database > Common Events (section 2) et la revue
systématique des 17 onglets de la fenêtre Database.

---

## 1. Moteur de jeu (`src/engine`)

**Statut : jamais implémenté, à aucune version connue du projet.**

- Le dossier `src/engine` est **vide** dans l'archive source officielle
  0.2.3 elle-même (pas une erreur de notre archive).
- Confirmé explicitement par le fichier `INSTALL` d'origine : *"Engine -
  Linux: Not ready"* et *"Engine - Windows: Not ready"*.
- Confirmé par le changelog officiel de la version 0.2.1 sur SourceForge :
  le moteur ne faisait à l'époque que charger les données XML, sans aucun
  rendu.
- Confirmé par plusieurs avis d'utilisateurs sur la page SourceForge du
  projet (2014, 2016, 2025) : aucun n'a jamais pu "jouer" un jeu créé avec
  l'éditeur, faute de bouton "Play"/moteur d'exécution.

**Conséquence concrète :** l'éditeur permet de construire un jeu complet
(cartes, bases de données, ressources), mais il n'existe **aucun moyen de
le lancer ou de le tester réellement**, ni dans l'éditeur (pas de mode
"playtest"), ni en dehors (pas d'exécutable de jeu généré).

---

## 2. Onglet Database > Common Events — IMPLÉMENTÉ

**Statut : implémenté par ce fork** (affichait auparavant uniquement
*"Not Yet Implemented"*).

**Ce qui a été fait :**

- **Modèle de données** (`projectdata_commonevent.*`) : le squelette
  d'origine n'avait ni `return` dans `getCommonEventNode()` ni dans
  `tryLoad()`. Un événement commun contient maintenant un nom, un
  déclencheur (appel / démarrage automatique / processus parallèle), un
  interrupteur optionnel et une liste de commandes d'événement. Lecture et
  écriture XML, fichier de stockage temporaire, constructeurs de copie et
  validation `tryLoad` sont complets.
- **Onglet** (`database_commonevents.*`) : liste avec « Array Size » (0 à
  5000, avec confirmation avant suppression), nom, déclencheur,
  interrupteur et éditeur de commandes (`EventView`).
- **Navigateur de commandes** (`browsecommonevents.*`) : réutilise celui
  des événements de carte. `BaseEvent::browseEvents` ne contenait qu'un
  `TODO` pour ce cas.
- **Carte de référence** : les 10 commandes qui exigent une carte (Call Map
  Event, Change Event Location, Conditional Branch, Flash Sprite, Hide
  Layer, Show Layer, Move Event, Pan Screen, Show Battle Animation, Store
  Event ID) reçoivent l'identifiant de la carte sélectionnée dans le Map
  Selector (`ProjectData::selectedMapID`), à la place d'un identifiant
  invalide qui faisait planter leurs dialogues. L'onglet affiche la carte
  utilisée.
- **Cas limites** : si aucune carte n'est sélectionnée ou si elle a été
  supprimée, ces commandes sont grisées dans le navigateur, et la
  modification d'une commande existante affiche un message au lieu de
  planter (`ProjectData::mapExists()`, garde dans `EventView`).

**Limites connues :**

1. **Pas de moteur de jeu** (point 1) : le déclencheur et l'interrupteur
   sont enregistrés mais n'ont aucun effet à l'exécution.
2. **Les ID d'événement sont résolus à l'exécution** sur la carte active,
   alors que les listes affichées dans l'éditeur proviennent de la carte
   de référence. Privilégier « le héros » ou « cet événement ».
3. **Tests** : cycle complet (insertion, sauvegarde, rechargement,
   modification) validé pour Call Map Event, Conditional Branch (avec
   blocs Vrai/Faux), Hide Layer et Change Event Location. Les 6 autres
   commandes dépendantes d'une carte (Show Layer, Store Event ID, Move
   Event, Flash Sprite, Pan Screen, Show Battle Animation) ont seulement
   été ouvertes et annulées. Les 11 types de condition s'ouvrent ; seule
   la condition « Variable » a été validée. Non testés : suppression de la
   carte alors que la Database est déjà ouverte, et la commande « Call
   Common Event ». Retour de test sous Windows : aucun bug constaté
   à la création d'événements communs.
4. **Incohérence préexistante, non modifiée** : « This Event » est
   enregistré avec `eventID="0"` dans les conditions de sprite et
   `eventID="-1"` dans les commandes.

---

## 3. Onglet Database > Monster Groups — IMPLÉMENTÉ

**Statut : implémenté par ce fork.**

L’onglet permet désormais de créer et supprimer des groupes, modifier leur
nom et leur alignement (manuel ou automatique), définir leur habitat pour
chaque terrain et composer leur disposition de monstres (monstre, position
X et Y). Les modifications sont enregistrées dans les données du projet.

**Corrections du modèle associées :** les constructeurs de copie copient
maintenant le véritable événement de bataille au lieu d’utiliser un pointeur
non initialisé, les accès aux positions et à l’habitat sont protégés contre
les indices invalides, et la sérialisation XML de l’habitat utilise la même
convention que sa lecture (`1` = terrain fréquenté, `0` = terrain absent).

**Limite connue :** l’événement de bataille du groupe reste un objet vide,
comme dans le code d’origine ; il ne peut pas encore être édité.

---

## 4. Conditionnelle OS pour la compilation multiplateforme — CORRIGÉE

**Statut : corrigée, sur la base de preuves tirées des builds officiels
d'origine (Linux/Windows/Mac, SourceForge, 0.2.3).**

Dans `src/editor/editor.pro`, la ligne suivante était codée en dur pour
Linux uniquement, avec un commentaire de l'auteur d'origine annonçant
l'intention de la rendre conditionnelle :
```
#Later these need to be moved into conditional based on OS
DEFINES += LIB_PREFIX=\"lib\" LIB_SUFFIX=\"so\"
```

**Méthode** : plutôt que de deviner les valeurs Windows/Mac, les trois
exécutables officiels publiés par l'auteur sur SourceForge (Linux
`.tar.bz2`, Windows `.exe`, Mac `.dmg`) ont été examinés directement
(extraction + inspection des chaînes binaires) pour observer les vrais
noms de fichiers de plugins utilisés en production :

| Plateforme | Preuve trouvée | Préfixe | Suffixe |
|---|---|---|---|
| Linux | `libimportrm2k3background.so` | `lib` | `so` |
| Windows | `importrm2k3background.dll` (dans l'installeur BitRock) | *(vide)* | `dll` |
| Mac | `libfmodex.dylib` (convention Mac standard, frameworks Qt4) | `lib` | `dylib` |

**Découverte annexe** : les dossiers `data/importers32` et
`data/importers64` du build Mac officiel sont **vides** — l'auteur
d'origine n'a jamais livré de plugins d'import fonctionnels pour Mac, dès
la sortie de la 0.2.3. La fonctionnalité "Import External Data" était donc
déjà cassée sur Mac dans la version officielle, indépendamment de ce
fork.

**Correctif appliqué**, avec les scopes qmake natifs `win32`/`macx` :
```
win32 {
	DEFINES += LIB_PREFIX=\"\" LIB_SUFFIX=\"dll\"
} else:macx {
	DEFINES += LIB_PREFIX=\"lib\" LIB_SUFFIX=\"dylib\"
} else {
	DEFINES += LIB_PREFIX=\"lib\" LIB_SUFFIX=\"so\"
}
```
Testé et validé sur Linux (seule plateforme disponible pour compiler ici)
: `qmake` résout correctement vers `lib`/`so` via la branche `else`,
compilation complète réussie sans régression. Les valeurs Windows/Mac
restent non testées à la compilation réelle (aucun environnement
Windows/Mac disponible ici), mais reposent sur des preuves directes tirées
des binaires officiels plutôt que sur une supposition.

**Important — limite connue** : corriger cette conditionnelle rend le
code source correctement préparé pour Windows/Mac, mais ne suffit pas à
produire des exécutables Windows/Mac depuis cet environnement (Linux
uniquement). Windows nécessiterait Qt5 et SDL2 compilés pour cible MinGW
(non disponibles en paquets ici) ; Mac nécessiterait le SDK Apple, dont la
licence interdit l'usage hors matériel Apple. Des builds réels pour ces
plateformes nécessitent une compilation sur une vraie machine Windows/Mac.

---

## 5. Import externe : échecs silencieux sans retour utilisateur

**Statut : lacune UX, jamais traitée par l'auteur d'origine.**

Testé lors de la revue systématique des 7 plugins d'import RM2K3 (point 3
du plan de test). Trois plugins peuvent échouer **complètement
silencieusement** — aucun message d'erreur, aucun avertissement — quand
l'image fournie ne correspond pas exactement au format/dimensions RM2K3
classique attendu :

- **Monster** : bug de code confirmé — `importrm2k3monster.cpp:62` appelle
  `QImage::pixelIndex()` sans vérifier que l'image source est bien en mode
  palette (`depth() <= 8`), contrairement au helper partagé
  `ImporterPlugin::drawImage()` qui fait cette vérification correctement.
  Sur une image en vraie couleur (24/32-bit), `pixelIndex()` échoue et
  retourne toujours 0, ce qui fait que tous les pixels sont traités comme
  transparents ; l'image résultante est alors jugée "vide" par
  `isImageEmpty()` et la sauvegarde est silencieusement sautée. **Confirmé
  fonctionnel avec une image à palette réelle** (test avec PNG 8-bit
  indexé réussi).
- **Battle Character** et **Face Set** : échec silencieux constaté avec
  une image de test ne respectant pas les dimensions/décalages fixes
  attendus (le découpage par rectangles codés en dur lit alors des zones
  hors limites ou non pertinentes, produisant une image jugée "vide").

Dans tous les cas, l'utilisateur ne reçoit **aucune indication** que
l'import a échoué — le dialogue se ferme normalement comme en cas de
succès. À corriger : (a) le bug `pixelIndex()` de Monster, et (b) ajouter
un message d'erreur explicite quand `isImageEmpty()` bloque une
sauvegarde, pour tous les plugins concernés.

---

## 6. Aperçu musical (Listen to Music) : affichage de durée incohérent avec Play Speed ≠ 100% — CORRIGÉ

**Statut : bug corrigé et validé.**

Testé lors du point 4 (audio en conditions réelles), via `Tools > Listen
to Music`. Quand le curseur "Play Speed" est modifié (ex. 200%), le champ
"Music Length" recalcule la durée totale affichée en fonction de la
vitesse demandée (ex. 3.0s → 1.5s), mais **la lecture réelle continue à
vitesse normale** — cohérent avec la limitation déjà documentée du nouveau
`AudioManager` (SDL2_mixer ne permet pas de rééchantillonnage temps réel
d'un flux musical streamé, contrairement aux effets sonores). Résultat :
l'affichage de la position se fige une fois qu'il atteint le "Total"
(erroné, trop court), alors que la lecture continue probablement en
arrière-plan (bouton Stop resté actif après le blocage de l'affichage).

**Confirmé sans impact sur le cas d'usage par défaut** : à vitesse 100%
(le réglage par défaut, donc le plus probable en usage normal), position
et durée totale restent parfaitement synchronisées et exactes tout au
long de la lecture.

À corriger : soit désactiver/griser le curseur "Play Speed" pour la
musique tant que le rééchantillonnage réel n'est pas implémenté, soit
faire en sorte que l'affichage de durée reflète la vitesse réellement
appliquée (1x) plutôt que la vitesse demandée mais ignorée.

**Correctif appliqué** (`musicbrowser.cpp`) : trois emplacements
divisaient à tort la durée/position par la vitesse *demandée* par
l'utilisateur (`sldrSpeed`), alors que `AudioManager` ignore délibérément
cette vitesse pour la musique (limitation SDL2_mixer déjà documentée) et
ne l'applique jamais réellement. Un bug de double-division existait même
dans le calcul de position (`musicPositionUpdated()`). Toutes les
divisions par `musicPlaySpeed` ont été retirées ; l'affichage utilise
maintenant directement les valeurs réelles renvoyées par `AudioManager`
(`getMusicLength()`/`getMusicPosition()`), et `musicPlaySpeed` est lu
après coup via `AudioManager::getMusicPlaySpeed()` (qui reflète la
vitesse réellement appliquée) plutôt que la valeur brute du curseur.
Testé et validé : à 200%, l'affichage montre maintenant la vraie durée
(3.0s) et la position progresse normalement jusqu'au bout, sans blocage.

---

## 7. Menu Project > Create Game Disk

**Statut : jamais implémenté.**

Testé lors du point 5 (Play Test / génération de jeu). Le clic ne produit
**aucun retour visuel et aucun fichier sur disque** — action totalement
silencieuse. Confirmé dans le code source :
`MainWindow::on_aCreateGameDisk_triggered()` ne contient que
`TODO("Implement function");`, une macro qui ne fait littéralement rien à
l'exécution. Cohérent avec le constat déjà fait sur le moteur de jeu
(point 1) : sans moteur, il n'y a de toute façon rien de "jouable" à
empaqueter dans un disque de jeu.

---

## 8. Fonctionnalités des générations RPG Maker plus récentes (VX, VX Ace, MV, MZ)

**Statut : piste lointaine, non engagée — recommandation de principe
seulement, à réévaluer le moment venu.**

Question posée par Sébastien : est-il envisageable d'intégrer à ce fork
les fonctionnalités apportées par les versions de RPG Maker sorties après
XP (VX, VX Ace, MV, MZ) ?

**Constat technique** : l'architecture actuelle d'OpenRPGMaker est
structurellement pensée pour RM2000/2003 jusque dans des détails très
concrets rencontrés pendant les tests de ce fork — taille de tuiles fixe
(16×16), rectangles de découpage codés en dur dans les importeurs,
constantes comme `NUM_PHASES=24`, absence totale de moteur de script. Les
générations suivantes changent ces conventions en profondeur (32×32 puis
48×48 pour les tuiles, moteurs de script Ruby puis JavaScript,
organisation des feuilles de ressources en catégories séparées — déjà
observé concrètement avec le pack de tuiles Time Fantasy testé au point
3). Faire tenir toutes ces générations dans un seul projet reviendrait à
une refonte architecturale complète, pas à un ajout de fonctionnalités.

**Recommandation** : plutôt que d'étendre ce projet indéfiniment, envisager
à terme deux projets distincts et séparés, utilisant ce fork comme base
de départ (réutilisation du pipeline de build, du système audio
SDL2_mixer, des patterns d'interface) mais avec un modèle de données et
des importeurs largement reconstruits pour chaque génération :
- Un projet reprenant les fonctionnalités RPG Maker VX / VX Ace
- Un projet reprenant les fonctionnalités RPG Maker MV / MZ

Cette séparation correspond à la réalité du domaine (ce sont déjà des
produits distincts dans la série RPG Maker elle-même), limite les risques
de régression sur le périmètre RM2K/2K3 tout juste stabilisé, et permet
à d'éventuels contributeurs de se concentrer sur la génération qui les
intéresse.

**Décidé avec Sébastien** : possibilité lointaine, pas un choix immédiat.
À reprendre une fois la phase actuelle (correction + fork GitHub)
terminée.

---

## 9. Traduction française de l'interface + sélecteur de langue

**Statut : faisable, cadré, non engagé — piste pour la phase
d'amélioration.**

Question posée par Sébastien : l'interface n'existe qu'en anglais,
est-il possible d'ajouter une traduction française complète avec un
sélecteur de langue dans un menu Options ?

**Constat technique favorable** : la quasi-totalité de l'interface est
construite via des fichiers `.ui` (Qt Designer), et le code généré par
Qt (`ui_*.h`) enveloppe déjà systématiquement chaque texte dans
`QCoreApplication::translate("Contexte", "Texte", nullptr)` — le
mécanisme d'internationalisation standard de Qt. Le gros du travail
mécanique (rendre chaque chaîne traduisible) est donc déjà fait, sans
qu'aucune modification n'ait été nécessaire pour ce fork.

**Reste à faire, sans risque architectural identifié :**
1. Extraire les chaînes traduisibles (`lupdate`)
2. Traduire vers le français (fichier `.ts`)
3. Compiler en `.qm` (`lrelease`)
4. Charger la traduction au démarrage via `QTranslator`, selon la langue
   choisie
5. Créer un menu/dialogue "Options" avec sélecteur de langue — n'existe
   pas encore dans l'éditeur (à ne pas confondre avec l'onglet "System"
   de la Database, qui concerne les données du jeu en cours de création,
   pas les préférences de l'éditeur lui-même)

À la différence du point 8 (générations RPG Maker récentes), ce chantier
est bien plus prévisible : pas de refonte de modèle de données, travail
mécanique et localisé.

---

## 10. Help Manual (aide) : contenu incomplet, bug Windows corrigé

**Statut : lecteur corrigé (à valider sous Windows) ; contenu à
rédiger.**

Signalé lors des tests de la version Windows : chaque page du manuel
affichait *« Le chemin réseau n'a pas été trouvé »* (`QtNetwork Error 203`).

- **Cause** : `HelpManual` construisait l'URL avec `"file://" + chemin`.
  Sous Windows, le chemin est de la forme `C:/openrpgmaker-dist/data/...` :
  Qt lisait `C` comme un nom d'hôte et en déduisait un chemin réseau
  `//c/openrpgmaker-dist/...`. Sous Linux, le chemin commence par `/`, donc
  l'URL était correcte. Reproduit avec un petit programme Qt : `host = "c"`
  avec l'ancien code.
- **Correctif** (`helpmanual.cpp`) : `QUrl::fromLocalFile()` pour construire
  l'URL (`file:///C:/...`) et `toLocalFile()` à la place de `path()`, qui
  perdait la lettre de lecteur. Validé : non-régression sous Linux
  (ouverture du manuel, page de tutoriel avec images, page de repli).
  **Non testé sous Windows** : à valider sur la prochaine compilation.
- **Contenu** : la fenêtre Database compte **18 onglets** (et non 17).
  Le manuel en documentait 3 (Tilesets, Terrain, Strings) et marquait à tort
  les autres « Not Yet Implemented » alors que seuls Common Events (avant
  ce fork) et Monster Groups l'étaient. Les pages des 17 onglets implémentés ont
  depuis été rédigées, en anglais et en français sur la même page ;
  l'aide contextuelle (bouton « Help » de la Database) les ouvre. Monster
  Groups reste « non implémenté ». La page
  « General Tutorials » était référencée sans fichier : c'est maintenant un
  espace réservé (`generaltutorials.html`).

---

## 11. Database : fonctions incomplètes découvertes en rédigeant le manuel

**Statut : jamais implémentées par l'auteur d'origine** (fonctions vides ou
messages « Not Implemented » dans le code).

- **Onglet Conditions : aperçu d'animation.** `animateSprite()` et
  `loadAnimationImage()` (`database_conditions.cpp`) ne contiennent que
  `TODO("Implement Function.")`. Le champ « Animation » (1 à 32) est bien
  enregistré, mais la zone d'aperçu n'affiche qu'un carré de remplacement.
- **Onglet Characters : bouton « Apply » de la classe.**
  `on_bApplyClass_clicked()` ne contient que `TODO("Implement function")` :
  le bouton ne fait rien (choisir une classe enregistre seulement son
  identifiant).
- **Onglet Characters : boutons « Configure » de « A.I. » et « Battle
  Event ».** Ils affichent seulement un message « This feature is not yet
  implemented. ».
- **Onglet Skills : « Animation > Set », « Play Preview » et son bouton
  outil.** Les trois boutons affichent seulement un message « This feature
  is not yet implemented. » (`database_skills.cpp`).
- **Onglet Items : arme, « Animation > Set ».** Même message
  « Not Implemented » ; de plus `weaponData->animationSettings` n'est pas
  relu à l'affichage (`TODO` dans `database_items.cpp`).
- **Onglet Items : objets de type Event.** La zone « Event » reste vide :
  `eventData->event` n'est pas géré (`TODO`), donc aucun éditeur
  d'événement n'existe pour ces objets.
- **Onglet Items : objets de type Switch.** Le code contient un `TODO`
  (« Handle switchData->switchID ») au chargement de l'objet : le
  comportement de l'interrupteur choisi après réouverture n'a pas été
  vérifié.
- **Onglet Monsters : boutons « Configure » de « Battle Event » et
  « A.I. ».** Ils affichent seulement un message « This feature is not yet
  implemented. » (`database_monsters.cpp`), comme sur l'onglet Characters.
  Les onglets Monster Animations et Character Sprites ne contiennent aucune
  fonction vide.
- **Onglet System : « Intro Screens > Configure ».** Le bouton appelle
  une fonction vide (`on_bConfigureIntroScreens_clicked()`) : il ne fait
  rien, sans même un message.
- **Onglet System : « Button Mapping > Configure ».** Il affiche
  seulement un message « Coming Soon : This feature is coming soon, once
  the engine is underway » (`database_system.cpp`).
- **Onglet Screen Layouts : « Battle Layout ».** L'éditeur de disposition
  de combat n'existe pas : la page affiche « Not Yet Implemented »
  (`screenlayouts_battlelayout.ui`).
- **Onglet Screen Layouts : objets « Image » de menu.** Récupérer l'image
  de carte ou de combat du sprite d'un personnage n'est pas implémenté
  (plusieurs `TODO` dans `menuimage.cpp`).
- Les onglets Battle Animations et Global Animations ne contiennent aucune
  fonction vide.
- **Objets de menu « tableau » (`MenuTableItem`).** La classe
  (`menutableitem.cpp`) est inachevée : constructeurs vides, dont celui qui
  lit le XML. `getItemNode()` n'avait pas d'instruction `return`
  (avertissement `-Wreturn-type`) ; elle renvoie maintenant un nœud valide,
  mais qui ne pourrait pas être relu. Aucun code trouvé ne crée de
  `MenuTableItem`.
- **Écrans d'introduction et événements de combat.** Les avertissements de
  paramètres inutilisés du compilateur signalent des fonctions à moitié
  écrites dans `projectdata_introscreen.cpp`, `configureintroscreens.cpp`
  (écrans d'introduction : voir aussi le bouton « Intro Screens » de
  l'onglet System) et `projectdata_battleevent.cpp` (événements de combat :
  voir aussi les boutons « Battle Event »). Non examiné en détail.

---

## 12. Random Map Generator : types de carte non terminés

**Statut : jamais terminés par l'auteur d'origine** (constaté dans le code,
non testé dans l'interface).

- Les types **Mountain-Like Structure**, **Town** et **Building** figurent
  dans la liste « Map Type » de la fenêtre « New Random Map », mais le code
  des générateurs correspondants est commenté avec des `TODO` du type
  « Uncomment ... when the ... Generator is ready »
  (`randommapgenerator.cpp`). Le bouton de réglages de ces types affiche
  seulement le message « This generator is not yet finished ». Les fichiers
  sources de Mountain et Town n'ont pas de fenêtre de réglages (`.ui`) et ne
  sont pas compilés.
- Les types Dungeon-Like Structure, Cavern, World Map et Maze sont
  implémentés ; le World Map a été essayé (réglages, génération et
  aperçu).

---

## Notes générales

- Le `README`, `TODO` et `NEWS` d'origine sont essentiellement vides
  (sections sans contenu) — l'auteur n'a jamais documenté formellement ses
  intentions au-delà de ce qui précède.
- Cette liste ne couvre que ce qui a été exploré jusqu'ici (création de
  projet/carte, les 17 onglets de la base de données, et Common Events). Elle sera
  complétée au fur et à mesure des tests des points suivants (import de
  données externes RM2K3, audio en conditions réelles, etc.).

---

## 🇬🇧 English

### Unimplemented or incomplete features

This document lists everything in OpenRPGMaker 0.2.3 that the original
author planned but never implemented, or left unfinished. It is updated
whenever the fork's functional testing finds something new. The fork is
now named **Open RPG Maker 2K3** (version 0.2.5).

**Last update:** random map generators (section 12), help manual and incomplete Database features (sections 10 and 11), after the implementation of
Database > Common Events (section 2) and the systematic review of the 17
tabs of the Database window.

---

## 1. Game engine (`src/engine`)

**Status: never implemented, at any known version of the project.**

- The `src/engine` folder is **empty** in the official 0.2.3 source
  archive itself (not an error in our archive).
- Confirmed by the original `INSTALL` file: *"Engine - Linux: Not ready"*
  and *"Engine - Windows: Not ready"*.
- Confirmed by the official 0.2.1 changelog on SourceForge: the engine
  only loaded the XML data, with no rendering.
- Confirmed by several user reviews on the project's SourceForge page
  (2014, 2016, 2025): nobody could ever "play" a game made with the
  editor, for lack of a "Play" button or runtime.

**Practical consequence:** the editor can build a complete game (maps,
databases, resources), but there is **no way to run or test it**, neither
in the editor (no "playtest" mode) nor outside (no generated game
executable).

---

## 2. Database > Common Events tab — IMPLEMENTED

**Status: implemented by this fork** (it previously only displayed
*"Not Yet Implemented"*).

**What was done:**

- **Data model** (`projectdata_commonevent.*`): the original skeleton had
  no `return` in `getCommonEventNode()` or `tryLoad()`. A common event now
  holds a name, a trigger (call / automatic start / parallel process), an
  optional switch and a list of event commands. XML load/save, temporary
  storage file, copy constructors and `tryLoad` validation are complete.
- **Tab** (`database_commonevents.*`): list with "Array Size" (0 to 5000,
  with a confirmation before deleting), name, trigger, switch and the
  command editor (`EventView`).
- **Command browser** (`browsecommonevents.*`): reuses the map events one.
  `BaseEvent::browseEvents` only contained a `TODO` for this case.
- **Reference map**: the 10 commands that need a map (Call Map Event,
  Change Event Location, Conditional Branch, Flash Sprite, Hide Layer, Show
  Layer, Move Event, Pan Screen, Show Battle Animation, Store Event ID) now
  receive the ID of the map selected in the Map Selector
  (`ProjectData::selectedMapID`), instead of an invalid ID that made their
  dialogs crash. The tab shows which map is used.
- **Edge cases**: if no map is selected or it was deleted, these commands
  are greyed out in the browser, and editing an existing one shows a
  message instead of crashing (`ProjectData::mapExists()`, guard in
  `EventView`).

**Known limitations:**

1. **No game engine** (point 1): the trigger and the switch are saved but
   have no runtime effect.
2. **Event IDs are resolved at runtime** on the active map, while the
   lists shown in the editor come from the reference map. Prefer "the
   hero" or "this event".
3. **Testing**: full cycle (insert, save, reload, edit) validated for Call
   Map Event, Conditional Branch (with True/False blocks), Hide Layer and
   Change Event Location. The other 6 map-dependent commands (Show Layer,
   Store Event ID, Move Event, Flash Sprite, Pan Screen, Show Battle
   Animation) were only opened and cancelled. All 11 condition types open;
   only the "Variable" condition was validated. Not tested: deleting the
   map while the Database is already open, and the "Call Common Event"
   command. Windows test feedback: no bug found when creating
   common events.
4. **Pre-existing inconsistency, left unchanged**: "This Event" is stored
   as `eventID="0"` in sprite conditions and `eventID="-1"` in commands.

---

## 3. Database > Monster Groups tab — IMPLEMENTED

**Status: implemented by this fork.**

The tab now supports creating and deleting groups, editing their name and
alignment (manual or automatic), defining their habitat for each terrain,
and composing their monster layout (monster, X position, and Y position).
Changes are saved with the project data.

**Related model fixes:** copy constructors now copy the actual battle event
instead of using an uninitialized pointer, position and habitat access is
protected against invalid indices, and XML habitat serialization uses the
same convention as loading (`1` = frequented terrain, `0` = absent terrain).

**Known limitation:** the group battle event remains an empty object, as in
the original code, and cannot be edited yet.

---

## 4. OS conditional for cross-platform builds — FIXED

**Status: fixed, based on evidence from the original official builds
(Linux/Windows/Mac, SourceForge, 0.2.3).**

In `src/editor/editor.pro`, the following line was hardcoded for Linux,
with a comment from the original author announcing the intent to make it
conditional:
```
#Later these need to be moved into conditional based on OS
DEFINES += LIB_PREFIX=\"lib\" LIB_SUFFIX=\"so\"
```

**Method:** instead of guessing the Windows/Mac values, the three official
executables published by the author on SourceForge (Linux `.tar.bz2`,
Windows `.exe`, Mac `.dmg`) were examined directly (extraction and binary
string inspection) to see the real plugin file names used in production:

| Platform | Evidence found | Prefix | Suffix |
|---|---|---|---|
| Linux | `libimportrm2k3background.so` | `lib` | `so` |
| Windows | `importrm2k3background.dll` (in the BitRock installer) | *(empty)* | `dll` |
| Mac | `libfmodex.dylib` (standard Mac convention, Qt4 frameworks) | `lib` | `dylib` |

**Side finding:** the `data/importers32` and `data/importers64` folders of
the official Mac build are **empty**: the original author never shipped
working import plugins for Mac, from the 0.2.3 release onwards. "Import
External Data" was therefore already broken on Mac in the official
version, independently of this fork.

**Fix applied**, with the native qmake `win32`/`macx` scopes:
```
win32 {
	DEFINES += LIB_PREFIX=\"\" LIB_SUFFIX=\"dll\"
} else:macx {
	DEFINES += LIB_PREFIX=\"lib\" LIB_SUFFIX=\"dylib\"
} else {
	DEFINES += LIB_PREFIX=\"lib\" LIB_SUFFIX=\"so\"
}
```
Tested and validated on Linux (the only platform available to build
here): `qmake` resolves to `lib`/`so` through the `else` branch, full build
succeeded with no regression. The Windows/Mac values remain untested at
build time (no Windows/Mac environment available here), but rely on direct
evidence from the official binaries rather than guesswork.

**Important, known limit:** fixing this conditional makes the source
correctly prepared for Windows/Mac, but is not enough to produce
Windows/Mac executables from this environment (Linux only). Windows would
need Qt5 and SDL2 built for a MinGW target (not available as packages
here); Mac would need the Apple SDK, whose license forbids use outside
Apple hardware. Real builds for those platforms require compiling on a
real Windows/Mac machine.

---

## 5. External import: silent failures with no user feedback

**Status: UX gap, never addressed by the original author.**

Found during the systematic review of the 7 RM2K3 import plugins. Three
plugins can fail **completely silently** (no error message, no warning)
when the supplied image does not exactly match the expected classic RM2K3
format/dimensions:

- **Monster**: confirmed code bug. `importrm2k3monster.cpp:62` calls
  `QImage::pixelIndex()` without checking that the source image is in
  palette mode (`depth() <= 8`), unlike the shared helper
  `ImporterPlugin::drawImage()` which checks it correctly. On a truecolor
  (24/32-bit) image, `pixelIndex()` fails and always returns 0, so every
  pixel is treated as transparent; the resulting image is then judged
  "empty" by `isImageEmpty()` and the save is silently skipped.
  **Confirmed working with a real palette image** (8-bit indexed PNG).
- **Battle Character** and **Face Set**: silent failure seen with a test
  image that does not match the expected fixed dimensions/offsets (the
  hardcoded rectangle slicing then reads out-of-bounds or irrelevant
  areas, producing an image judged "empty").

In every case the user gets **no indication** that the import failed; the
dialog closes as it would on success. To fix: (a) the Monster
`pixelIndex()` bug, and (b) add an explicit error message when
`isImageEmpty()` blocks a save, for all affected plugins.

---

## 6. Music preview (Listen to Music): duration display inconsistent with Play Speed ≠ 100% — FIXED

**Status: bug fixed and validated.**

Found during point 4 (real-world audio), via `Tools > Listen to Music`.
When the "Play Speed" slider is changed (e.g. 200%), the "Music Length"
field recomputes the displayed total duration from the requested speed
(e.g. 3.0s → 1.5s), but **actual playback keeps running at normal speed**,
consistent with the already documented limitation of the new
`AudioManager` (SDL2_mixer cannot resample a streamed music in real time,
unlike sound effects). As a result the position display freezes once it
reaches the (wrong, too short) "Total", while playback probably continues
in the background (Stop button still active).

**No impact on the default use case:** at 100% speed (the default),
position and total duration stay perfectly synchronized and accurate.

**Fix applied** (`musicbrowser.cpp`): three places wrongly divided the
duration/position by the speed *requested* by the user (`sldrSpeed`),
whereas `AudioManager` deliberately ignores that speed for music
(documented SDL2_mixer limitation) and never applies it. A double-division
bug even existed in the position computation (`musicPositionUpdated()`).
All divisions by `musicPlaySpeed` were removed; the display now directly
uses the real values returned by `AudioManager`
(`getMusicLength()`/`getMusicPosition()`), and `musicPlaySpeed` is read
afterwards through `AudioManager::getMusicPlaySpeed()` (which reflects the
speed actually applied) rather than the raw slider value. Tested and
validated: at 200%, the display now shows the real duration (3.0s) and the
position advances normally to the end, with no freeze.

---

## 7. Project > Create Game Disk menu

**Status: never implemented.**

Found during point 5 (Play Test / game generation). Clicking it produces
**no visual feedback and no file on disk**: a totally silent action.
Confirmed in the source: `MainWindow::on_aCreateGameDisk_triggered()` only
contains `TODO("Implement function");`, a macro that does literally
nothing at runtime. Consistent with the game engine finding (point 1):
without an engine there is nothing "playable" to package into a game disk.

---

## 8. Features from newer RPG Maker generations (VX, VX Ace, MV, MZ)

**Status: distant lead, not pursued; a principle recommendation only, to
be reassessed when the time comes.**

Question asked by Sébastien: is it feasible to bring the features of the
RPG Maker versions released after XP (VX, VX Ace, MV, MZ) into this fork?

**Technical finding:** the current OpenRPGMaker architecture is
structurally built around RM2000/2003, down to very concrete details met
while testing this fork: fixed tile size (16×16), hardcoded slicing
rectangles in the importers, constants such as `NUM_PHASES=24`, and a total
absence of a scripting engine. Later generations change these conventions
deeply (32×32 then 48×48 tiles, Ruby then JavaScript scripting engines,
resource sheets organized in separate categories, already seen with the
Time Fantasy tile pack tested at point 3). Fitting all these generations
into a single project would amount to a complete architectural rewrite,
not a feature addition.

**Recommendation:** rather than extending this project indefinitely,
consider, later on, two distinct and separate projects using this fork as a
starting point (reusing the build pipeline, the SDL2_mixer audio system and
the interface patterns) but with largely rebuilt data models and importers
for each generation:
- One project reproducing RPG Maker VX / VX Ace features
- One project reproducing RPG Maker MV / MZ features

This split matches the reality of the domain (they are already distinct
products in the RPG Maker series itself), limits regression risk on the
just-stabilized RM2K/2K3 scope, and lets potential contributors focus on
the generation they care about.

**Decided with Sébastien:** a distant possibility, not an immediate choice.
To be resumed once the current phase (fixes + GitHub fork) is complete.

---

## 9. French UI translation + language selector

**Status: feasible, scoped, not started: a lead for the improvement
phase.**

Question asked by Sébastien: the interface only exists in English; can a
complete French translation be added, with a language selector in an
Options menu?

**Favorable technical finding:** nearly the whole interface is built from
`.ui` files (Qt Designer), and the Qt-generated code (`ui_*.h`) already
wraps every text in `QCoreApplication::translate("Context", "Text",
nullptr)`, Qt's standard internationalization mechanism. The bulk of the
mechanical work (making each string translatable) is therefore already
done, with no change needed for this fork.

**Remaining work, with no architectural risk identified:**
1. Extract the translatable strings (`lupdate`)
2. Translate to French (`.ts` file)
3. Compile to `.qm` (`lrelease`)
4. Load the translation at startup through `QTranslator`, according to the
   chosen language
5. Create an "Options" menu/dialog with a language selector, which does
   not exist yet in the editor (not to be confused with the Database
   "System" tab, which covers the game being created, not the editor's own
   preferences)

Unlike point 8 (newer RPG Maker generations), this task is far more
predictable: no data model rewrite, mechanical and localized work.

---

## 10. Help Manual: incomplete content, Windows bug fixed

**Status: viewer fixed (to be validated on Windows); content still to be
written.**

Reported while testing the Windows build: every manual page displayed
*"Le chemin réseau n'a pas été trouvé"* (network path not found,
`QtNetwork Error 203`).

- **Cause**: `HelpManual` built the URL as `"file://" + path`. On Windows
  the path looks like `C:/openrpgmaker-dist/data/...`: Qt read `C` as a
  host name and derived a network path `//c/openrpgmaker-dist/...`. On
  Linux the path starts with `/`, so the URL was correct. Reproduced with
  a small Qt program: `host = "c"` with the old code.
- **Fix** (`helpmanual.cpp`): `QUrl::fromLocalFile()` to build the URL
  (`file:///C:/...`) and `toLocalFile()` instead of `path()`, which dropped
  the drive letter. Validated: no regression on Linux (manual opens,
  tutorial page with images, fallback page). **Not tested on Windows**: to
  be validated on the next build.
- **Content**: the Database window has **18 tabs** (not 17). The manual
  documented 3 of them (Tilesets, Terrain, Strings) and wrongly marked the
  others "Not Yet Implemented", whereas only Common Events (before this
  fork) and Monster Groups were. The pages of the 17 implemented tabs have
  since been written, in English and French on the same page; the context
  help (Database "Help" button) opens them. Monster Groups remains "not
  implemented". The "General Tutorials" page
  was listed with no file: it is now a placeholder
  (`generaltutorials.html`).

---

## 11. Database: incomplete features found while writing the manual

**Status: never implemented by the original author** (empty functions or
"Not Implemented" messages in the code).

- **Conditions tab: animation preview.** `animateSprite()` and
  `loadAnimationImage()` (`database_conditions.cpp`) only contain
  `TODO("Implement Function.")`. The "Animation" field (1 to 32) is saved,
  but the preview area only shows a placeholder square.
- **Characters tab: the class "Apply" button.** `on_bApplyClass_clicked()`
  only contains `TODO("Implement function")`: the button does nothing
  (choosing a class only records its ID).
- **Characters tab: the "Configure" buttons of "A.I." and "Battle
  Event".** They only display a "This feature is not yet implemented."
  message.
- **Skills tab: "Animation > Set", "Play Preview" and its tool button.**
  All three only display a "This feature is not yet implemented." message
  (`database_skills.cpp`).
- **Items tab: weapon "Animation > Set".** Same "Not Implemented" message;
  in addition `weaponData->animationSettings` is not read back when the
  item is displayed (`TODO` in `database_items.cpp`).
- **Items tab: Event items.** The "Event" area stays empty:
  `eventData->event` is not handled (`TODO`), so no event editor exists for
  these items.
- **Items tab: Switch items.** The code contains a `TODO` ("Handle
  switchData->switchID") when the item is loaded: how the chosen switch
  behaves after reopening has not been verified.
- **Monsters tab: the "Configure" buttons of "Battle Event" and
  "A.I.".** They only display a "This feature is not yet implemented."
  message (`database_monsters.cpp`), as on the Characters tab. The Monster
  Animations and Character Sprites tabs contain no empty function.
- **System tab: "Intro Screens > Configure".** The button calls an empty
  function (`on_bConfigureIntroScreens_clicked()`): it does nothing, not
  even a message.
- **System tab: "Button Mapping > Configure".** It only displays a
  "Coming Soon: This feature is coming soon, once the engine is underway"
  message (`database_system.cpp`).
- **Screen Layouts tab: "Battle Layout".** The battle layout editor does
  not exist: the page displays "Not Yet Implemented"
  (`screenlayouts_battlelayout.ui`).
- **Screen Layouts tab: menu "Image" objects.** Getting the map or battle
  sprite image of a character's sprite is not implemented (several `TODO`
  in `menuimage.cpp`).
- The Battle Animations and Global Animations tabs contain no empty
  function.
- **"Table" menu objects (`MenuTableItem`).** The class
  (`menutableitem.cpp`) is unfinished: empty constructors, including the
  one that reads the XML. `getItemNode()` had no `return` statement
  (`-Wreturn-type` warning); it now returns a valid node, which could not be
  read back. No code found creates a `MenuTableItem`.
- **Intro screens and battle events.** The unused-parameter warnings of the
  compiler point to half-written functions in `projectdata_introscreen.cpp`,
  `configureintroscreens.cpp` (intro screens: see also the "Intro Screens"
  button of the System tab) and `projectdata_battleevent.cpp` (battle
  events: see also the "Battle Event" buttons). Not examined in detail.

---

## 12. Random Map Generator: unfinished map types

**Status: never finished by the original author** (seen in the code, not
tested in the interface).

- The **Mountain-Like Structure**, **Town** and **Building** types are
  listed in the "Map Type" box of the "New Random Map" window, but the code
  of the matching generators is commented out with `TODO` notes such as
  "Uncomment ... when the ... Generator is ready"
  (`randommapgenerator.cpp`). The settings button of these types only
  displays the message "This generator is not yet finished". The source
  files of Mountain and Town have no settings window (`.ui`) and are not
  compiled.
- The Dungeon-Like Structure, Cavern, World Map and Maze types are
  implemented; the World Map was tried (settings, generation and preview).

---

## General notes

- The original `README`, `TODO` and `NEWS` are essentially empty
  (sections with no content): the author never formally documented their
  intentions beyond the above.
- This list only covers what has been explored so far (project/map
  creation, the 17 Database tabs, and Common Events).
