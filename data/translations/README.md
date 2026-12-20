# Traductions / Translations

Les sources Qt sont dans `openrpgmaker2k3_fr.ts` et le catalog compilé utilisé
à l'exécution est `openrpgmaker2k3_fr.qm`. Le dossier est copié avec `data/`
dans les jeux exportés.

Premier lot livré : contexte `Engine` et fenêtre `MainWindow`, soit 123
messages. Les autres contextes restent à ajouter par lots.

Pour extraire les chaînes après une modification du moteur ou de la fenêtre
principale, puis recompiler le catalog :

```sh
lupdate src/editor/mainwindow.ui src/editor/mainwindow.cpp \
  src/engine/engine.cpp src/engine/main.cpp \
  -ts data/translations/openrpgmaker2k3_fr.ts
lrelease data/translations/openrpgmaker2k3_fr.ts \
  -qm data/translations/openrpgmaker2k3_fr.qm
```

The Qt sources are in `openrpgmaker2k3_fr.ts`; the compiled catalog loaded at
runtime is `openrpgmaker2k3_fr.qm`. This directory is copied with `data/` into
exported games.

First delivered batch: `Engine` and `MainWindow` contexts, 123 messages total.
Other contexts remain to be added in batches.

To extract strings after changing the engine or main window, then rebuild the
catalog:

```sh
lupdate src/editor/mainwindow.ui src/editor/mainwindow.cpp \
  src/engine/engine.cpp src/engine/main.cpp \
  -ts data/translations/openrpgmaker2k3_fr.ts
lrelease data/translations/openrpgmaker2k3_fr.ts \
  -qm data/translations/openrpgmaker2k3_fr.qm
```
