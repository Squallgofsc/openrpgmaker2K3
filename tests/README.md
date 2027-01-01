# Tests / Tests

## Français

Les tests utilisent des dossiers temporaires et ne modifient pas les projets de l’utilisateur.

Préparer d’abord un build Qt6 :

```sh
mkdir -p build
cd build
qmake6 ../OpenRPGMaker2K3.pro
make -j2
cd ..
```

Valider le catalogue de traduction (4 923 messages, 200 contextes) :

```sh
python3 tests/check_translations.py
```

Lancer toutes les suites Linux :

```sh
QT_QPA_PLATFORM=offscreen bash tests/run_tests.sh build
```

Suites individuelles :

- `tests/run_randommap_tests.sh build` : générateurs de cartes, tailles maximales, graines, répétitions et tuiles invalides ;
- `tests/run_importer_tests.sh build` : validateurs d’images, allers-retours XML des tuiles de carte et intégrité des 137 fichiers XML ;
- `tests/run_engine_tests.sh` : chargement, rendu, clavier, collisions directionnelles, événements de message et projets invalides du moteur ;
- `tests/run_ui_tests.sh build` : construction et affichage offscreen des fenêtres principales, des 18 onglets de la Database, Create/Open Project, Loading, About, BrowseMapEvents, MapProperties, ConfigureEvent_DisplayMessage et VariableSelector en anglais et en français, avec changement de langue à chaud et vérification des couleurs `ColorButton` ;

Build et tests avec AddressSanitizer/UndefinedBehaviorSanitizer :

```sh
bash tests/run_sanitizer_tests.sh build-sanitizer
```

Les scripts de tests réutilisent les objets de build GNU/Linux. Les jobs Windows et macOS de la CI effectuent le build Qt6 et le contrôle du moteur sur ces plateformes.

## English

The tests use temporary directories and do not modify user projects.

Build Qt6 first:

```sh
mkdir -p build
cd build
qmake6 ../OpenRPGMaker2K3.pro
make -j2
cd ..
```

Validate the translation catalog (4,923 messages, 200 contexts):

```sh
python3 tests/check_translations.py
```

Run all Linux test suites:

```sh
QT_QPA_PLATFORM=offscreen bash tests/run_tests.sh build
```

Individual suites:

- `tests/run_randommap_tests.sh build`: map generators, maximum sizes, seeds, repeated generation and invalid tiles;
- `tests/run_importer_tests.sh build`: image validators, map tile XML round-trips and integrity of all 137 XML files;
- `tests/run_engine_tests.sh`: engine loading, rendering, keyboard input, directional collisions, event messages and invalid projects;
- `tests/run_ui_tests.sh build`: offscreen construction and display of the main windows, all 18 Database tabs, Create/Open Project, Loading, About, BrowseMapEvents, MapProperties, ConfigureEvent_DisplayMessage and VariableSelector in English and French, including live language switching and ColorButton color checks;

Build and test with AddressSanitizer/UndefinedBehaviorSanitizer:

```sh
bash tests/run_sanitizer_tests.sh build-sanitizer
```

The test scripts reuse GNU/Linux build objects. The Windows and macOS CI jobs build Qt6 and check the engine on those platforms.
