# Compiler Open RPG Maker 2K3 / Build Open RPG Maker 2K3

> 🇫🇷 Guide multiplateforme Qt6, SDL2 et SDL2_mixer. La version est lue dans
> `VERSION.pri` (actuellement **0.5.0**).
>
> 🇬🇧 Multiplatform build guide using Qt6, SDL2 and SDL2_mixer. The version is
> read from `VERSION.pri` (currently **0.5.0**).

Les commandes ci-dessous partent d'un clone du dépôt. Les exécutables sont
écrits à la racine du clone à cause des directives `DESTDIR` des fichiers
`.pro`; utilisez un dossier de build séparé pour ne pas mélanger les fichiers
générés avec les sources.

The commands below start from a repository clone. Executables are written at
the clone root because of the `DESTDIR` directives in the `.pro` files; use a
separate build directory to keep generated files out of the sources.

---

## 🇫🇷 Français

### Linux — Ubuntu/Debian

#### 1. Installer les dépendances

```sh
sudo apt update
sudo apt install -y build-essential pkg-config qt6-base-dev qmake6 \
  qt6-tools-dev qt6-tools-dev-tools qt6-l10n-tools \
  libsdl2-dev libsdl2-mixer-dev
```

Le script du dépôt fait la même installation :

```sh
./install_deps.sh
```

QtWebKit n'est pas nécessaire : le manuel utilise `QTextBrowser`.

#### 2. Compiler

```sh
git clone https://github.com/Squallgofsc/openrpgmaker2K3.git openrpgmaker2k3-src
cd openrpgmaker2k3-src
mkdir -p build
cd build
qmake6 ../OpenRPGMaker2K3.pro
make -j"$(nproc)"
```

Si seul `qmake` est disponible, utilisez `qmake` à la place de `qmake6`.
Les binaires `OpenRPGMaker2K3` et `OpenRPGMaker2K3Engine`, ainsi que les
plugins d'import, sont générés à la racine du clone.

#### 3. Tester

Depuis la racine du clone :

```sh
export QT_QPA_PLATFORM=offscreen
python3 tests/check_translations.py
bash tests/run_randommap_tests.sh build
bash tests/run_importer_tests.sh build
bash tests/run_engine_tests.sh
bash tests/run_ui_tests.sh build
QT_QPA_PLATFORM=offscreen ./OpenRPGMaker2K3Engine --check data/xmlfiles
```

Pour les sanitizers ASan/UBSan :

```sh
JOBS=4 bash tests/run_sanitizer_tests.sh build-sanitizer
```

#### 4. Créer le package Linux

Après une compilation réussie :

```sh
bash scripts/package_release.sh linux
```

Le script crée un dossier `dist/` et une archive
`dist/openrpgmaker2k3-<version>-linux-x86_64.tar.gz` contenant les exécutables,
le dossier `data/`, les plugins d'import et `run.sh`. Le runtime Qt6/SDL2 doit
être installé sur la machine cible, sauf si vous ajoutez vous-même un
déploiement des bibliothèques avec votre outil de packaging préféré.

### macOS — Homebrew

#### 1. Installer les dépendances

```sh
brew install qtbase qttools sdl2 sdl2_mixer readline pkg-config
export PATH="$(brew --prefix qtbase)/bin:$PATH"
export PKG_CONFIG_PATH="$(brew --prefix qtbase)/lib/pkgconfig:$(brew --prefix sdl2)/lib/pkgconfig:$(brew --prefix sdl2_mixer)/lib/pkgconfig:$(brew --prefix readline)/lib/pkgconfig${PKG_CONFIG_PATH:+:$PKG_CONFIG_PATH}"
```

#### 2. Compiler

```sh
git clone https://github.com/Squallgofsc/openrpgmaker2K3.git openrpgmaker2k3-src
cd openrpgmaker2k3-src
mkdir -p build
cd build
qmake6 ../OpenRPGMaker2K3.pro
make -j"$(sysctl -n hw.ncpu)"
```

Les bundles `.app` sont générés à la racine du clone et les plugins dans
`data/importers64/`. Le build macOS utilise les scopes qmake `macx`
(`lib`/`.dylib`).

#### 3. Tester et créer le package

```sh
cd ..
QT_QPA_PLATFORM=offscreen ./OpenRPGMaker2K3Engine.app/Contents/MacOS/OpenRPGMaker2K3Engine --check data/xmlfiles
bash scripts/package_release.sh macos
```

Le package `dist/openrpgmaker2k3-<version>-macos-x86_64.tar.gz` (ou le dossier
correspondant sur Apple Silicon) contient les bundles et `data/`. Si
`macdeployqt` est disponible, le script l'utilise pour déployer les
bibliothèques Qt dans les bundles.

### Windows — MSYS2 UCRT64

#### 1. Installer l'environnement

1. Installer [MSYS2](https://www.msys2.org/) en conservant `C:\msys64`.
2. Ouvrir le terminal **MSYS2 UCRT64**, pas le terminal MSYS2 generic.
3. Vérifier et mettre à jour :

```sh
echo $MSYSTEM   # doit afficher UCRT64
pacman -Syu
```

#### 2. Installer les dépendances

Dans **MSYS2 UCRT64** :

```sh
pacman -S --needed base-devel mingw-w64-ucrt-x86_64-toolchain \
  mingw-w64-ucrt-x86_64-qt6-base mingw-w64-ucrt-x86_64-qt6-tools \
  mingw-w64-ucrt-x86_64-qt6-multimedia \
  mingw-w64-ucrt-x86_64-sdl2-compat mingw-w64-ucrt-x86_64-sdl2-mixer \
  mingw-w64-ucrt-x86_64-pkg-config mingw-w64-ucrt-x86_64-git
```

#### 3. Récupérer les sources et compiler

```sh
cd /c/
git clone https://github.com/Squallgofsc/openrpgmaker2K3.git openrpgmaker2k3-src
cd openrpgmaker2k3-src
mkdir -p build
cd build
qmake6 ../OpenRPGMaker2K3.pro
make -j4
```

Si `qmake6` n'est pas trouvé, utiliser `qmake`. Les exécutables
`OpenRPGMaker2K3.exe`, `OpenRPGMaker2K3Engine.exe` et les plugins `.dll` sont
générés à la racine du clone. Éviter un dossier synchronisé par OneDrive.

#### 4. Tester et créer le package Windows

Depuis la racine du clone, dans le terminal MSYS2 :

```sh
QT_QPA_PLATFORM=offscreen ./OpenRPGMaker2K3Engine.exe --check data/xmlfiles
bash scripts/package_release.sh windows
```

Le script crée `dist/openrpgmaker2k3-<version>-windows-x86_64.zip`. Il copie les
exécutables, `data/` et les plugins, puis utilise `windeployqt6` (ou
`windeployqt`) pour les DLL Qt. Les DLL SDL2 sont copiés depuis
`/ucrt64/bin` ; les runtimes MinGW présents à cet endroit le sont aussi.
Tester ensuite
`OpenRPGMaker2K3.exe` depuis l'explorateur Windows, pas seulement depuis
MSYS2.

#### Problems fréquents

- **`qmake6: command not found`** : ouvrir **MSYS2 UCRT64** et vérifier les
  paquets Qt6 de l'étape 2.
- **DLL Qt ou SDL2 manquante** : relancer l'étape 4 et vérifier
  `platforms/qwindows.dll`, `SDL2.dll` et `SDL2_mixer.dll` dans le package.
- **Erreur `pkg-config`** : installer `mingw-w64-ucrt-x86_64-pkg-config`.
- **Compilation lente** : réduire `-j4` à `-j2` si la machine manque de
  mémoire.

---

## 🇬🇧 English

### Linux — Ubuntu/Debian

#### 1. Install dependencies

```sh
sudo apt update
sudo apt install -y build-essential pkg-config qt6-base-dev qmake6 \
  qt6-tools-dev qt6-tools-dev-tools qt6-l10n-tools \
  libsdl2-dev libsdl2-mixer-dev
```

The repository script performs the same installation:

```sh
./install_deps.sh
```

QtWebKit is not required; the help manual uses `QTextBrowser`.

#### 2. Build

```sh
git clone https://github.com/Squallgofsc/openrpgmaker2K3.git openrpgmaker2k3-src
cd openrpgmaker2k3-src
mkdir -p build
cd build
qmake6 ../OpenRPGMaker2K3.pro
make -j"$(nproc)"
```

If only `qmake` is available, use `qmake` instead of `qmake6`. The
`OpenRPGMaker2K3` and `OpenRPGMaker2K3Engine` binaries and the import plugins
are generated at the clone root.

#### 3. Test

From the clone root:

```sh
export QT_QPA_PLATFORM=offscreen
python3 tests/check_translations.py
bash tests/run_randommap_tests.sh build
bash tests/run_importer_tests.sh build
bash tests/run_engine_tests.sh
bash tests/run_ui_tests.sh build
QT_QPA_PLATFORM=offscreen ./OpenRPGMaker2K3Engine --check data/xmlfiles
```

For ASan/UBSan sanitizers:

```sh
JOBS=4 bash tests/run_sanitizer_tests.sh build-sanitizer
```

#### 4. Create the Linux package

After a successful build:

```sh
bash scripts/package_release.sh linux
```

The script creates `dist/` and
`dist/openrpgmaker2k3-<version>-linux-x86_64.tar.gz`, containing the executables,
`data/`, import plugins and `run.sh`. The Qt6/SDL2 runtime must be installed
on the target machine unless you deploy the libraries yourself with your
preferred packaging tool.

### macOS — Homebrew

#### 1. Install dependencies

```sh
brew install qtbase qttools sdl2 sdl2_mixer readline pkg-config
export PATH="$(brew --prefix qtbase)/bin:$PATH"
export PKG_CONFIG_PATH="$(brew --prefix qtbase)/lib/pkgconfig:$(brew --prefix sdl2)/lib/pkgconfig:$(brew --prefix sdl2_mixer)/lib/pkgconfig:$(brew --prefix readline)/lib/pkgconfig${PKG_CONFIG_PATH:+:$PKG_CONFIG_PATH}"
```

#### 2. Build

```sh
git clone https://github.com/Squallgofsc/openrpgmaker2K3.git openrpgmaker2k3-src
cd openrpgmaker2k3-src
mkdir -p build
cd build
qmake6 ../OpenRPGMaker2K3.pro
make -j"$(sysctl -n hw.ncpu)"
```

The `.app` bundles are generated at the clone root and plugins in
`data/importers64/`. The macOS build uses the qmake `macx` scopes
(`lib`/`.dylib`).

#### 3. Test and create the package

```sh
cd ..
QT_QPA_PLATFORM=offscreen ./OpenRPGMaker2K3Engine.app/Contents/MacOS/OpenRPGMaker2K3Engine --check data/xmlfiles
bash scripts/package_release.sh macos
```

The package `dist/openrpgmaker2k3-<version>-macos-x86_64.tar.gz` (or the matching
folder on Apple Silicon) contains the bundles and `data/`. If `macdeployqt`
is available, the script uses it to deploy Qt libraries into the bundles.

### Windows — MSYS2 UCRT64

#### 1. Install the environment

1. Install [MSYS2](https://www.msys2.org/), keeping `C:\msys64`.
2. Open the **MSYS2 UCRT64** terminal, not the generic MSYS2 terminal.
3. Check and update:

```sh
echo $MSYSTEM   # must print UCRT64
pacman -Syu
```

#### 2. Install dependencies

In **MSYS2 UCRT64**:

```sh
pacman -S --needed base-devel mingw-w64-ucrt-x86_64-toolchain \
  mingw-w64-ucrt-x86_64-qt6-base mingw-w64-ucrt-x86_64-qt6-tools \
  mingw-w64-ucrt-x86_64-qt6-multimedia \
  mingw-w64-ucrt-x86_64-sdl2-compat mingw-w64-ucrt-x86_64-sdl2-mixer \
  mingw-w64-ucrt-x86_64-pkg-config mingw-w64-ucrt-x86_64-git
```

#### 3. Get the sources and build

```sh
cd /c/
git clone https://github.com/Squallgofsc/openrpgmaker2K3.git openrpgmaker2k3-src
cd openrpgmaker2k3-src
mkdir -p build
cd build
qmake6 ../OpenRPGMaker2K3.pro
make -j4
```

If `qmake6` is not found, use `qmake`. `OpenRPGMaker2K3.exe`,
`OpenRPGMaker2K3Engine.exe` and the `.dll` import plugins are generated at the
clone root. Avoid a OneDrive-synchronized folder.

#### 4. Test and create the Windows package

From the clone root, in the MSYS2 terminal:

```sh
QT_QPA_PLATFORM=offscreen ./OpenRPGMaker2K3Engine.exe --check data/xmlfiles
bash scripts/package_release.sh windows
```

The script creates `dist/openrpgmaker2k3-<version>-windows-x86_64.zip`. It copies
the executables, `data/` and plugins, then uses `windeployqt6` (or
`windeployqt`) for the Qt DLLs. SDL2 DLLs are copied from `/ucrt64/bin`;
MinGW runtimes present there are copied too. Test `OpenRPGMaker2K3.exe` from
Windows Explorer, not only from MSYS2.

#### Common problems

- **`qmake6: command not found`**: open **MSYS2 UCRT64** and check the Qt6
  packages from step 2.
- **Missing Qt or SDL2 DLL**: repeat step 4 and check for
  `platforms/qwindows.dll`, `SDL2.dll` and `SDL2_mixer.dll` in the package.
- **`pkg-config` error**: install `mingw-w64-ucrt-x86_64-pkg-config`.
- **Slow build**: reduce `-j4` to `-j2` on machines with limited memory.

---

## Releases

For the repeatable version bump, tag and GitHub Release process, see
**[RELEASES.md](RELEASES.md)**. The GitHub Actions workflow
`.github/workflows/release.yml` builds and uploads the three packages when a
tag `v<version>` is pushed.
