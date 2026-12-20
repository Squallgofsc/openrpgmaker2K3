# Traductions / Translations

Les sources Qt sont dans `openrpgmaker2k3_fr.ts` et le catalog compilé utilisé
à l'exécution est `openrpgmaker2k3_fr.qm`. Le dossier est copié avec `data/`
dans les jeux exportés.

Premiers lots livrés : contexts `Engine`, `MainWindow`, les 18 contexts de la
Database, `CreateProject`, `OpenProject`, `Loading`, `GameDisk` et `About`, soit 1062 messages. Les autres
contexts restent à ajouter par lots.

Pour extraire les chaînes des contexts déjà couverts, puis recompiler le catalog :

```sh
lupdate src/editor/mainwindow.ui src/editor/mainwindow.cpp \
  src/engine/engine.cpp src/engine/main.cpp \
  src/editor/database*.ui src/editor/database*.cpp \
  src/editor/createproject.ui src/editor/createproject.cpp \
  src/editor/openproject.ui src/editor/openproject.cpp \
  src/editor/loading.ui src/editor/loading.cpp \
  src/editor/gamedisk.cpp \
  src/editor/about.ui \
  -ts data/translations/openrpgmaker2k3_fr.ts
lrelease data/translations/openrpgmaker2k3_fr.ts \
  -qm data/translations/openrpgmaker2k3_fr.qm
```

The Qt sources are in `openrpgmaker2k3_fr.ts`; the compiled catalog loaded at
runtime is `openrpgmaker2k3_fr.qm`. This directory is copied with `data/` into
exported games.

First batches delivered: `Engine`, `MainWindow`, all 18 Database contexts,
`CreateProject`, `OpenProject`, `Loading`, `GameDisk` and `About`, 1062 messages total. Other contexts remain
to be added in batches.

To extract strings from the contexts already covered, then rebuild the catalog:

```sh
lupdate src/editor/mainwindow.ui src/editor/mainwindow.cpp \
  src/engine/engine.cpp src/engine/main.cpp \
  src/editor/database*.ui src/editor/database*.cpp \
  src/editor/createproject.ui src/editor/createproject.cpp \
  src/editor/openproject.ui src/editor/openproject.cpp \
  src/editor/loading.ui src/editor/loading.cpp \
  src/editor/gamedisk.cpp \
  src/editor/about.ui \
  -ts data/translations/openrpgmaker2k3_fr.ts
lrelease data/translations/openrpgmaker2k3_fr.ts \
  -qm data/translations/openrpgmaker2k3_fr.qm
```
