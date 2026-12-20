# Traductions / Translations

Les sources Qt sont dans `openrpgmaker2k3_fr.ts` et le catalog compilé utilisé
à l'exécution est `openrpgmaker2k3_fr.qm`. Le dossier est copié avec `data/`
dans les jeux exportés.

Premiers lots livrés : contexts `Engine`, `MainWindow` et les 18 contexts de
la Database, soit 1013 messages. Les autres contexts restent à ajouter par lots.

Pour extraire les chaînes des contexts déjà couverts, puis recompiler le catalog :

```sh
lupdate src/editor/mainwindow.ui src/editor/mainwindow.cpp \
  src/engine/engine.cpp src/engine/main.cpp \
  src/editor/database.ui src/editor/database.cpp \
  src/editor/database_tilesets.ui src/editor/database_tilesets.cpp \
  src/editor/database_terrain.ui src/editor/database_terrain.cpp \
  src/editor/database_classes.ui src/editor/database_classes.cpp \
  src/editor/database_monsters.ui src/editor/database_monsters.cpp \
  src/editor/database_attributes.ui src/editor/database_attributes.cpp \
  src/editor/database_commonevents.ui src/editor/database_commonevents.cpp \
  src/editor/database_monstergroups.ui src/editor/database_monstergroups.cpp \
  src/editor/database_screenlayouts.ui src/editor/database_screenlayouts.cpp \
  src/editor/database_characters.ui src/editor/database_characters.cpp \
  src/editor/database_charactersprites.ui src/editor/database_charactersprites.cpp \
  src/editor/database_skills.ui src/editor/database_skills.cpp \
  src/editor/database_items.ui src/editor/database_items.cpp \
  src/editor/database_conditions.ui src/editor/database_conditions.cpp \
  src/editor/database_system.ui src/editor/database_system.cpp \
  src/editor/database_battleanimations.ui src/editor/database_battleanimations.cpp \
  src/editor/database_globalanimations.ui src/editor/database_globalanimations.cpp \
  src/editor/database_monsteranimations.ui src/editor/database_monsteranimations.cpp \
  src/editor/database_strings.ui src/editor/database_strings.cpp \
  -ts data/translations/openrpgmaker2k3_fr.ts
lrelease data/translations/openrpgmaker2k3_fr.ts \
  -qm data/translations/openrpgmaker2k3_fr.qm
```

The Qt sources are in `openrpgmaker2k3_fr.ts`; the compiled catalog loaded at
runtime is `openrpgmaker2k3_fr.qm`. This directory is copied with `data/` into
exported games.

First batches delivered: `Engine`, `MainWindow` and all 18 Database contexts,
1013 messages total. Other contexts remain to be added in batches.

To extract strings from the contexts already covered, then rebuild the catalog:

```sh
lupdate src/editor/mainwindow.ui src/editor/mainwindow.cpp \
  src/engine/engine.cpp src/engine/main.cpp \
  src/editor/database.ui src/editor/database.cpp \
  src/editor/database_tilesets.ui src/editor/database_tilesets.cpp \
  src/editor/database_terrain.ui src/editor/database_terrain.cpp \
  src/editor/database_classes.ui src/editor/database_classes.cpp \
  src/editor/database_monsters.ui src/editor/database_monsters.cpp \
  src/editor/database_attributes.ui src/editor/database_attributes.cpp \
  src/editor/database_commonevents.ui src/editor/database_commonevents.cpp \
  src/editor/database_monstergroups.ui src/editor/database_monstergroups.cpp \
  src/editor/database_screenlayouts.ui src/editor/database_screenlayouts.cpp \
  src/editor/database_characters.ui src/editor/database_characters.cpp \
  src/editor/database_charactersprites.ui src/editor/database_charactersprites.cpp \
  src/editor/database_skills.ui src/editor/database_skills.cpp \
  src/editor/database_items.ui src/editor/database_items.cpp \
  src/editor/database_conditions.ui src/editor/database_conditions.cpp \
  src/editor/database_system.ui src/editor/database_system.cpp \
  src/editor/database_battleanimations.ui src/editor/database_battleanimations.cpp \
  src/editor/database_globalanimations.ui src/editor/database_globalanimations.cpp \
  src/editor/database_monsteranimations.ui src/editor/database_monsteranimations.cpp \
  src/editor/database_strings.ui src/editor/database_strings.cpp \
  -ts data/translations/openrpgmaker2k3_fr.ts
lrelease data/translations/openrpgmaker2k3_fr.ts \
  -qm data/translations/openrpgmaker2k3_fr.qm
```
