# Compiler Open RPG Maker 2K3 sous Windows / Build Open RPG Maker 2K3 on Windows

> 🇫🇷 Guide de compilation avec Qt6, MSYS2 et SDL2.🇬🇧 Build guide using Qt6, MSYS2 and SDL2.

## 🇫🇷 Français

### 1. Installer l’environnement

1. Télécharger et installer [MSYS2](https://www.msys2.org/), en conservant le dossier `C:\msys64`.
2. Ouvrir le terminal **MSYS2 UCRT64** depuis le menu Démarrer. Ne pas utiliser le terminal MSYS2 generic.
3. Vérifier l’environnement :
   ```sh
   echo $MSYSTEM
   ```
   La réponse doit être `UCRT64`.
4. Mettre MSYS2 à jour, puis rouvrir le terminal si demandé :
   ```sh
   pacman -Syu
   ```

### 2. Installer les dépendances

Dans le terminal **MSYS2 UCRT64** :

```sh
pacman -S --needed base-devel mingw-w64-ucrt-x86_64-toolchain \
  mingw-w64-ucrt-x86_64-qt6-base mingw-w64-ucrt-x86_64-qt6-tools \
  mingw-w64-ucrt-x86_64-qt6-multimedia mingw-w64-ucrt-x86_64-SDL2 \
  mingw-w64-ucrt-x86_64-SDL2_mixer mingw-w64-ucrt-x86_64-pkgconf \
  mingw-w64-ucrt-x86_64-git
```

QtWebKit n’est pas nécessaire : le manuel utilise `QTextBrowser`.

### 3. Récupérer les sources

```sh
cd /c/
git clone https://github.com/Squallgofsc/openrpgmaker2K3.git openrpgmaker2k3-src
cd openrpgmaker2k3-src
```

Sous MSYS2, `C:\openrpgmaker2k3-src` s’écrit `/c/openrpgmaker2k3-src`. Éviter un dossier synchronisé par OneDrive.

### 4. Compiler

Depuis la racine du dépôt :

```sh
qmake6 OpenRPGMaker2K3.pro
mingw32-make -j4
```

Si `qmake6` n’est pas disponible dans l’installation, utiliser `qmake`. L’exécutable `OpenRPGMaker2K3.exe`, le moteur `OpenRPGMaker2K3Engine.exe` et les plugins d’import sont générés dans le dépôt.

### 5. Préparer une version autonome

```sh
mkdir -p /c/openrpgmaker2k3-dist
cp OpenRPGMaker2K3.exe /c/openrpgmaker2k3-dist/
cp -r data /c/openrpgmaker2k3-dist/
cd /c/openrpgmaker2k3-dist
/ucrt64/bin/windeployqt6 OpenRPGMaker2K3.exe
cp /ucrt64/bin/SDL2.dll /ucrt64/bin/SDL2_mixer.dll .
```

`windeployqt6` copie les DLL Qt et les plugins nécessaires, notamment `platforms/qwindows.dll`. Le dossier `data` contient le manuel et les plugins d’import. Tester ensuite `OpenRPGMaker2K3.exe` depuis l’explorateur Windows, pas seulement depuis MSYS2.

### 6. Problems fréquents

- **`qmake6: command not found`** : ouvrir **MSYS2 UCRT64** et réinstaller les paquets Qt6 de l’étape 2.
- **DLL Qt ou SDL2 manquante au lancement** : relancer l’étape 5 et vérifier la présence de `platforms/qwindows.dll`, `SDL2.dll` et `SDL2_mixer.dll`.
- **Erreur `pkg-config`** : installer `mingw-w64-ucrt-x86_64-pkgconf`.
- **Compilation très lente** : réduire `-j4` à `-j2` si la machine manque de mémoire.

Cette procédure n’a pas été exécutée sur une machine Windows dans l’environnement de développement Linux ; elle doit être validée sur Windows.

---

## 🇬🇧 English

### 1. Install the environment

1. Download and install [MSYS2](https://www.msys2.org/), keeping the default `C:\msys64` folder.
2. Open the **MSYS2 UCRT64** terminal from the Start menu. Do not use the generic MSYS2 terminal.
3. Check the environment:
   ```sh
   echo $MSYSTEM
   ```
   It must print `UCRT64`.
4. Update MSYS2 and reopen the terminal if requested:
   ```sh
   pacman -Syu
   ```

### 2. Install dependencies

In the **MSYS2 UCRT64** terminal:

```sh
pacman -S --needed base-devel mingw-w64-ucrt-x86_64-toolchain \
  mingw-w64-ucrt-x86_64-qt6-base mingw-w64-ucrt-x86_64-qt6-tools \
  mingw-w64-ucrt-x86_64-qt6-multimedia mingw-w64-ucrt-x86_64-SDL2 \
  mingw-w64-ucrt-x86_64-SDL2_mixer mingw-w64-ucrt-x86_64-pkgconf \
  mingw-w64-ucrt-x86_64-git
```

QtWebKit is not required; the help manual uses `QTextBrowser`.

### 3. Get the sources

```sh
cd /c/
git clone https://github.com/Squallgofsc/openrpgmaker2K3.git openrpgmaker2k3-src
cd openrpgmaker2k3-src
```

In MSYS2, `C:\openrpgmaker2k3-src` is written `/c/openrpgmaker2k3-src`. Avoid a OneDrive-synchronized folder.

### 4. Build

From the repository root:

```sh
qmake6 OpenRPGMaker2K3.pro
mingw32-make -j4
```

If `qmake6` is unavailable, use `qmake`. The build produces `OpenRPGMaker2K3.exe`, the `OpenRPGMaker2K3Engine.exe` engine, and the import plugins in the repository.

### 5. Create a standalone distribution

```sh
mkdir -p /c/openrpgmaker2k3-dist
cp OpenRPGMaker2K3.exe /c/openrpgmaker2k3-dist/
cp -r data /c/openrpgmaker2k3-dist/
cd /c/openrpgmaker2k3-dist
/ucrt64/bin/windeployqt6 OpenRPGMaker2K3.exe
cp /ucrt64/bin/SDL2.dll /ucrt64/bin/SDL2_mixer.dll .
```

`windeployqt6` copies the Qt DLLs and required plugins, including `platforms/qwindows.dll`. The `data` folder contains the help manual and import plugins. Test `OpenRPGMaker2K3.exe` from Windows Explorer, not only from MSYS2.

### 6. Common problems

- **`qmake6: command not found`**: open **MSYS2 UCRT64** and reinstall the Qt6 packages from step 2.
- **Missing Qt or SDL2 DLL at startup**: repeat step 5 and check for `platforms/qwindows.dll`, `SDL2.dll`, and `SDL2_mixer.dll`.
- **`pkg-config` error**: install `mingw-w64-ucrt-x86_64-pkgconf`.
- **Slow build**: reduce `-j4` to `-j2` on machines with limited memory.

This procedure has not been run on Windows in the Linux development environment; it must be validated on Windows.
