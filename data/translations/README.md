# Traductions / Translations

Les sources Qt sont dans `openrpgmaker2k3_fr.ts` et le catalogue compilé
utilisé à l’exécution est `openrpgmaker2k3_fr.qm`. Le dossier est copié avec
`data/` dans les jeux exportés.

Le catalogue FR/EN couvre l’éditeur, le moteur, les fenêtres et dialogues,
les descriptions d’événements et les imports. Il contient **4 923 messages
terminés, 0 inachevé, dans 200 contextes**. Les identifiants techniques, les
chemins de ressources, les placeholders Qt et le HTML sont préservés.

Validation du catalogue et de l’extraction Qt :

```sh
python3 tests/check_translations.py
```

Après modification du fichier `.ts`, recompiler le catalogue avec les outils
Qt6 (adapter le chemin si nécessaire) :

```sh
lrelease data/translations/openrpgmaker2k3_fr.ts \
  -qm data/translations/openrpgmaker2k3_fr.qm
```

The Qt sources are in `openrpgmaker2k3_fr.ts`; the compiled catalog loaded at
runtime is `openrpgmaker2k3_fr.qm`. This directory is copied with `data/` into
exported games.

The FR/EN catalog covers the editor, engine, windows and dialogs, event
descriptions and importers. It contains **4,923 finished messages, 0
unfinished, in 200 contexts**. Technical identifiers, resource paths, Qt
placeholders and HTML are preserved.

Validate the catalog and Qt extraction:

```sh
python3 tests/check_translations.py
```

After editing the `.ts` file, recompile the catalog with the Qt6 tools
(adjust the path if necessary):

```sh
lrelease data/translations/openrpgmaker2k3_fr.ts \
  -qm data/translations/openrpgmaker2k3_fr.qm
```
