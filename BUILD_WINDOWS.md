# Compiler Open RPG Maker 2K3 (fork Qt5/SDL2) sur Windows — Guide détaillé

> 🇫🇷 Guide en français ci-dessous. 🇬🇧 English version after the French one.

Ce guide décrit, étape par étape, comment compiler un exécutable Windows
à partir des sources de ce fork. Il est écrit pour quelqu'un qui n'a
jamais compilé de projet Qt sous Windows.

## Pourquoi MSYS2, et pas l'installeur Qt officiel ?

Ce projet utilise le module **QtWebKit**, qui a été **retiré des
distributions officielles de Qt à partir de la version 5.6** (2016).
L'installeur Qt officiel (Qt Online Installer) ne propose donc plus ce
module pour aucune version de Qt5 raisonnablement récente.

La solution retenue ici est **MSYS2**, un environnement qui fournit des
paquets Qt5 pré-compilés incluant un portage communautaire actif de
QtWebKit (paquet `mingw-w64-x86_64-qtwebkit`, toujours maintenu à ce
jour). C'est la méthode la plus fiable pour obtenir un environnement de
compilation complet et cohérent sans avoir à recompiler QtWebKit
soi-même depuis les sources (ce qui prendrait plusieurs heures et
nécessiterait de nombreux outils annexes : Perl, Python, Ruby, gperf,
bison, flex, ICU...).

## Étape 1 — Installer MSYS2

1. Télécharger l'installeur officiel depuis **https://www.msys2.org/**
   (fichier `msys2-x86_64-<date>.exe`).
2. Lancer l'installeur, laisser le dossier d'installation par défaut
   (`C:\msys64`), terminer l'installation.
3. À la fin de l'installation, une fenêtre de terminal MSYS2 s'ouvre
   automatiquement. Fermer cette fenêtre.
4. Depuis le menu Démarrer de Windows, chercher et ouvrir
   **"MSYS2 MinGW x64"** (⚠️ pas "MSYS2 CLANG64", ni "MSYS2 UCRT64", ni
   "MSYS2 MSYS" tout court — bien choisir précisément **"MSYS2 MinGW
   x64"**, aussi affiché `MINGW64`, c'est un terminal différent des
   autres icônes installées). On peut vérifier qu'on est au bon endroit
   à tout moment avec :
   ```sh
   echo $MSYSTEM
   ```
   qui doit afficher `MINGW64`.

## Étape 2 — Mettre à jour MSYS2

Dans le terminal **"MSYS2 MinGW x64"** qui vient de s'ouvrir, taper :

```sh
pacman -Syu
```

Répondre `O` (oui) si demandé. Le terminal va probablement se fermer
tout seul à la fin de cette étape (normal, une mise à jour du cœur du
système l'exige). **Rouvrir "MSYS2 MinGW x64"** depuis le menu Démarrer,
puis relancer une seconde fois :

```sh
pacman -Syu
```

Répéter jusqu'à ce que la commande indique qu'il n'y a plus rien à
mettre à jour ("there is nothing to do").

## Étape 3 — Installer les outils de compilation et les dépendances

Toujours dans **"MSYS2 MinGW x64"**, installer en une seule commande
tout ce qui est nécessaire :

```sh
pacman -S --needed base-devel mingw-w64-x86_64-toolchain \
  mingw-w64-x86_64-qt5-base mingw-w64-x86_64-qt5-tools \
  mingw-w64-x86_64-qt5-multimedia mingw-w64-x86_64-qtwebkit \
  mingw-w64-x86_64-SDL2 mingw-w64-x86_64-SDL2_mixer \
  mingw-w64-x86_64-make
```

- Répondre `O` (oui) à toutes les questions de confirmation
  (sélectionner "all" si un choix de paquets multiples est proposé).
- Cette installation télécharge plusieurs centaines de Mo — elle peut
  prendre entre 10 et 30 minutes selon la connexion.
- Si une commande échoue avec une erreur de miroir/serveur, relancer
  simplement la même commande (les serveurs MSYS2 sont parfois
  temporairement indisponibles).
- Pacman installe automatiquement toutes les dépendances nécessaires
  (dont les bibliothèques de décodage audio utilisées par
  SDL2_mixer — FLAC, mpg123, Opus, Vorbis — inutile de les demander
  séparément).

## Étape 4 — Récupérer les sources du projet

Deux méthodes possibles :

**Méthode A — via Git (recommandée si vous comptez suivre les mises à
jour)**
```sh
pacman -S --needed git
cd /c/
git clone https://github.com/<votre-compte>/<nom-du-depot>.git openrpgmaker2k3-src
cd openrpgmaker2k3-src
```

**Méthode B — depuis l'archive téléchargée sur GitHub**
1. Télécharger `openrpgmaker2k3-0.2.5-source.zip` depuis la page
   des releases GitHub du projet.
2. L'extraire, par exemple dans `C:\openrpgmaker2k3-src`.
3. Dans le terminal MSYS2 :
```sh
cd /c/openrpgmaker2k3-src/openrpgmaker2k3-0.2.5-source
```

⚠️ **Important sur les chemins** : dans le terminal MSYS2, un chemin
Windows comme `C:\openrpgmaker2k3-src` s'écrit `/c/openrpgmaker2k3-src`
(lettre de lecteur en minuscule, précédée d'un slash, puis des slashs
au lieu des antislashs).

⚠️ **Éviter OneDrive** : si votre dossier utilisateur Windows est
synchronisé avec OneDrive, ne placez pas les sources dans un dossier
synchronisé (ex. `Bureau`, `Documents`). La synchronisation peut
verrouiller des fichiers pendant la compilation et provoquer des
erreurs difficiles à diagnostiquer. Préférez un chemin simple comme
`C:\openrpgmaker2k3-src`.

## Étape 5 — Compiler

Toujours dans le même terminal, en étant bien positionné dans le dossier
qui contient `OpenRPGMaker2K3.pro` :

```sh
qmake-qt5 OpenRPGMaker2K3.pro
mingw32-make
```

(Le paquet MSYS2 installe l'exécutable sous le nom `qmake-qt5` et non
`qmake`, pour éviter tout conflit avec une éventuelle installation Qt6
en parallèle.)

- La compilation complète (éditeur + 7 plugins d'import) prend
  généralement entre 10 et 25 minutes selon la machine.
- En cas d'erreur de compilation, copier le message d'erreur complet
  affiché dans le terminal — c'est ce qu'il faudra fournir pour obtenir
  de l'aide (ouvrir une issue sur le dépôt GitHub du projet).
- À la fin, l'exécutable `OpenRPGMaker2K3.exe` est créé à la racine du
  projet (là où se trouve `OpenRPGMaker2K3.pro`).
- L'icône `openrpgmaker.ico` est intégrée à l'exécutable (`RC_ICONS` dans
  `src/editor/editor.pro`). Si l'explorateur Windows affiche encore une icône
  générique, il peut s'agir de son cache d'icônes : déplacer ou renommer le
  fichier, ou redémarrer l'explorateur, le rafraîchit.
- L'exécutable est volumineux (environ 300 Mo) car il contient les
  informations de débogage (`CONFIG += debug` dans `editor.pro`). Pour le
  réduire, on peut exécuter `strip OpenRPGMaker2K3.exe` : cette commande
  supprime ces informations (optionnel, à faire sur la copie de
  distribution).

**Erreurs de compilation connues et déjà corrigées dans ce fork** : les
versions de ce dépôt intègrent déjà les correctifs nécessaires pour
compiler proprement avec MSYS2 (désactivation des macros `UNICODE`
incompatibles avec la bibliothèque XML embarquée, dans tous les
fichiers `.pro` du projet et des plugins). Si vous partez d'une version
plus ancienne du code et rencontrez une erreur du type
`cannot convert 'const char [...]' to 'const wchar_t*'`, voir la section
"Problèmes fréquents" en fin de guide.

## Étape 6 — Rendre l'exécutable autonome (déploiement)

`OpenRPGMaker2K3.exe`, tel que compilé, dépend de nombreuses DLL qui se
trouvent dans l'environnement MSYS2 mais ne sont pas installées sur un
Windows "normal". Pour pouvoir distribuer/exécuter le programme en
dehors du terminal MSYS2 (double-clic normal depuis l'explorateur
Windows), il faut rassembler ces DLL à côté de l'exécutable.

**Cette étape a été testée en conditions réelles et la méthode
ci-dessous couvre correctement toute la chaîne de dépendances**
(y compris les dépendances indirectes de SDL2_mixer pour la lecture de
divers formats audio, qui ne sont pas toujours détectées en une seule
passe).

1. Créer un dossier de distribution et y copier l'exécutable et les
   données du projet :
   ```sh
   cd /c/openrpgmaker2k3-0.2.5-source   # le dossier qui contient OpenRPGMaker2K3.exe
   mkdir -p /c/openrpgmaker2k3-dist
   cp OpenRPGMaker2K3.exe /c/openrpgmaker2k3-dist/
   cp -r data /c/openrpgmaker2k3-dist/
   cd /c/openrpgmaker2k3-dist
   ```
   ⚠️ Ces commandes utilisent des chemins relatifs : lancez-les **depuis le
   dossier des sources** (celui où vous avez lancé `mingw32-make`). Ne
   recopiez pas le `$` ni le `~` de l'invite du terminal, seulement les
   commandes.

2. Copier les plugins Qt indispensables au démarrage de l'application
   (sans le plugin "platforms", l'application ne peut pas s'afficher du
   tout, même si toutes les DLL sont présentes) :
   ```sh
   mkdir -p platforms imageformats
   cp /mingw64/share/qt5/plugins/platforms/qwindows.dll platforms/
   cp /mingw64/share/qt5/plugins/imageformats/*.dll imageformats/
   ```

3. Copier automatiquement **toutes** les DLL nécessaires, en résolvant
   la chaîne complète de dépendances (l'exécutable, les plugins
   d'import, et les DLL déjà copiées peuvent eux-mêmes dépendre
   d'autres DLL) :
   ```sh
   prev_count=-1
   count=0
   while [ "$count" -ne "$prev_count" ]; do
     prev_count=$count
     for f in *.exe *.dll data/importers64/*.dll platforms/*.dll imageformats/*.dll; do
       [ -f "$f" ] && ldd "$f" 2>/dev/null
     done | grep "=> /mingw64/bin" | awk '{print $3}' | sort -u | xargs -I{} cp -n {} /c/openrpgmaker2k3-dist/
     count=$(ls *.dll 2>/dev/null | wc -l)
   done
   echo "Terminé : $count DLL au total à la racine du dossier."
   ```
   Cette boucle relance l'analyse tant que de nouvelles DLL sont
   trouvées — elle s'arrête automatiquement une fois que plus rien de
   nouveau n'apparaît, quelle que soit la profondeur de la chaîne de
   dépendances.

4. **Tester** : depuis l'explorateur Windows (pas le terminal MSYS2),
   double-cliquer sur `OpenRPGMaker2K3.exe` dans `C:\openrpgmaker2k3-dist`.
   L'application doit se lancer et s'afficher normalement.

   Si un message signale encore une DLL manquante (rare après l'étape
   3, mais possible si un nouveau composant est ajouté au projet plus
   tard), noter son nom exact et relancer simplement la boucle de
   l'étape 3 — si la DLL existe bien dans `/mingw64/bin`, elle sera
   trouvée et copiée automatiquement dès qu'un fichier déjà présent
   dans le dossier en dépend explicitement.

## Dossier utilisateur et migration

Au premier lancement, Open RPG Maker 2K3 crée (ou utilise) le dossier
`.OpenRPGMaker2K3` dans votre dossier utilisateur Windows (par exemple
`C:\Users\<vous>\.OpenRPGMaker2K3`). Si un ancien dossier
`.OpenRPGMaker` existe et que le nouveau n'existe pas encore, il est
**renommé automatiquement** : vos projets et vos réglages sont conservés.

## Problèmes fréquents

**`qmake: command not found`**
→ Vous n'êtes pas dans le terminal **"MSYS2 MinGW x64"** (vérifier avec
`echo $MSYSTEM`, qui doit afficher `MINGW64`), ou l'étape 3 a échoué.
Relancer l'étape 3. Utiliser `qmake-qt5` et non `qmake` (voir étape 5).

**Erreur mentionnant `QtWebKit` ou `QtWebKitWidgets` introuvable**
→ Le paquet `mingw-w64-x86_64-qtwebkit` n'a pas été installé
correctement. Relancer :
```sh
pacman -S mingw-w64-x86_64-qtwebkit
```

**Erreur de compilation `cannot convert 'const char [...]' to 'const
wchar_t*'` dans `xmlParser.h` ou un fichier l'utilisant**
→ Qt/MinGW active par défaut les macros `UNICODE`/`_UNICODE` pour les
builds Windows, ce qui bascule la bibliothèque XML embarquée du projet
en mode "grands caractères" (`wchar_t`), incompatible avec le reste du
code qui utilise des chaînes classiques partout. Ce fork désactive déjà
ces macros dans tous les fichiers `.pro` du projet
(`DEFINES -= UNICODE _UNICODE` dans un bloc `win32 { }`). Si l'erreur
apparaît malgré tout, vérifier que cette ligne est bien présente dans
`src/editor/editor.pro` **et** dans les 8 fichiers `.pro` du dossier
`src/editor/importers/*/`, puis supprimer tous les `Makefile` existants
et relancer `qmake-qt5` + `mingw32-make` depuis zéro.

**`-bash: /home/<utilisateur>: Is a directory`** (ou `/c/Users/...`)
→ Un `~` (ou un `$`) de l'invite du terminal a été recopié au début de la
ligne : Git Bash remplace `~` par votre dossier personnel et tente de
l'exécuter. Retapez la commande sans ce caractère.

**`cp: cannot stat 'OpenRPGMaker2K3.exe': No such file or directory`**
→ Vous n'êtes pas dans le dossier des sources. Revenez dans le dossier où
vous avez lancé `mingw32-make` (celui qui contient `OpenRPGMaker2K3.exe`)
avec `cd`, vérifiez avec `ls OpenRPGMaker2K3.exe`, puis relancez les
commandes.

**L'exécutable se lance dans le terminal MSYS2 mais pas depuis
l'explorateur Windows ("DLL introuvable")**
→ Il manque des DLL à côté de l'exécutable : reprendre l'étape 6 dans
son intégralité, en particulier la boucle de l'étape 6.3 qui couvre
l'ensemble de la chaîne de dépendances.

**"This application failed to start because no Qt platform plugin
could be initialized"**
→ Il manque le dossier `platforms/` avec `qwindows.dll` à côté de
l'exécutable (étape 6.2). C'est une erreur différente d'une DLL
manquante : même avec toutes les DLL présentes, Qt a besoin de ce
plugin pour savoir comment afficher une fenêtre sous Windows.

**La compilation est très lente ou semble bloquée**
→ Normal pour la première compilation complète (des centaines de
fichiers). Patienter ; si le terminal n'affiche vraiment plus rien
pendant plus de 10 minutes sans aucune activité disque, interrompre avec
`Ctrl+C` et relancer `mingw32-make` (la compilation reprendra là où
elle s'était arrêtée).

## Pour les mises à jour futures du projet

Si le code source évolue (nouvelles corrections publiées sur GitHub) :
```sh
cd /c/openrpgmaker2k3-src   # ou l'emplacement choisi à l'étape 4
git pull
qmake-qt5 OpenRPGMaker2K3.pro
mingw32-make
```
Puis recopier le nouvel `OpenRPGMaker2K3.exe` par-dessus celui du dossier
de distribution (étape 6, point 1) — inutile de refaire les étapes 6.2
et 6.3 si les dépendances (DLL) n'ont pas changé entre-temps.

---

# Building Open RPG Maker 2K3 (Qt5/SDL2 fork) on Windows — Detailed guide

This guide describes, step by step, how to build a Windows executable from
the sources of this fork. It is written for someone who has never built a
Qt project on Windows.

## Why MSYS2, and not the official Qt installer?

This project uses the **QtWebKit** module, which was **removed from the
official Qt distributions from version 5.6 on** (2016). The official Qt
installer (Qt Online Installer) therefore no longer offers this module for
any reasonably recent Qt5 version.

The solution chosen here is **MSYS2**, an environment that provides
prebuilt Qt5 packages including an actively maintained community port of
QtWebKit (package `mingw-w64-x86_64-qtwebkit`, still maintained today). It
is the most reliable way to get a complete and consistent build environment
without having to rebuild QtWebKit from source (which would take several
hours and require many extra tools: Perl, Python, Ruby, gperf, bison, flex,
ICU...).

## Step 1 — Install MSYS2

1. Download the official installer from **https://www.msys2.org/** (file
   `msys2-x86_64-<date>.exe`).
2. Run the installer, keep the default install folder (`C:\msys64`) and
   finish the installation.
3. At the end of the installation, an MSYS2 terminal window opens
   automatically. Close this window.
4. From the Windows Start menu, search for and open **"MSYS2 MinGW x64"**
   (⚠️ not "MSYS2 CLANG64", nor "MSYS2 UCRT64", nor plain "MSYS2 MSYS":
   pick exactly **"MSYS2 MinGW x64"**, also shown as `MINGW64`; it is a
   different terminal from the other installed icons). You can check that
   you are in the right place at any time with:
   ```sh
   echo $MSYSTEM
   ```
   which must display `MINGW64`.

## Step 2 — Update MSYS2

In the **"MSYS2 MinGW x64"** terminal that just opened, type:

```sh
pacman -Syu
```

Answer `Y` (yes) if asked. The terminal will probably close by itself at
the end of this step (normal: updating the core of the system requires it).
**Reopen "MSYS2 MinGW x64"** from the Start menu, then run a second time:

```sh
pacman -Syu
```

Repeat until the command reports that there is nothing left to update
("there is nothing to do").

## Step 3 — Install the build tools and the dependencies

Still in **"MSYS2 MinGW x64"**, install everything that is needed with a
single command:

```sh
pacman -S --needed base-devel mingw-w64-x86_64-toolchain \
  mingw-w64-x86_64-qt5-base mingw-w64-x86_64-qt5-tools \
  mingw-w64-x86_64-qt5-multimedia mingw-w64-x86_64-qtwebkit \
  mingw-w64-x86_64-SDL2 mingw-w64-x86_64-SDL2_mixer \
  mingw-w64-x86_64-make
```

- Answer `Y` (yes) to all the confirmation questions (select "all" if a
  choice among several packages is offered).
- This installation downloads several hundred MB: it can take between 10
  and 30 minutes depending on the connection.
- If a command fails with a mirror/server error, simply run the same
  command again (the MSYS2 servers are sometimes temporarily unavailable).
- Pacman automatically installs all the necessary dependencies (including
  the audio decoding libraries used by SDL2_mixer — FLAC, mpg123, Opus,
  Vorbis — there is no need to ask for them separately).

## Step 4 — Get the project sources

Two possible methods:

**Method A — with Git (recommended if you want to follow the updates)**
```sh
pacman -S --needed git
cd /c/
git clone https://github.com/<votre-compte>/<nom-du-depot>.git openrpgmaker2k3-src
cd openrpgmaker2k3-src
```

**Method B — from the archive downloaded from GitHub**
1. Download `openrpgmaker2k3-0.2.5-source.zip` from the GitHub releases
   page of the project.
2. Extract it, for example into `C:\openrpgmaker2k3-src`.
3. In the MSYS2 terminal:
```sh
cd /c/openrpgmaker2k3-src/openrpgmaker2k3-0.2.5-source
```

⚠️ **Important about paths**: in the MSYS2 terminal, a Windows path such as
`C:\openrpgmaker2k3-src` is written `/c/openrpgmaker2k3-src` (lowercase
drive letter preceded by a slash, then slashes instead of backslashes).

⚠️ **Avoid OneDrive**: if your Windows user folder is synchronized with
OneDrive, do not put the sources in a synchronized folder (e.g. `Desktop`,
`Documents`). Synchronization can lock files during the build and cause
errors that are hard to diagnose. Prefer a simple path such as
`C:\openrpgmaker2k3-src`.

## Step 5 — Build

Still in the same terminal, positioned in the folder that contains
`OpenRPGMaker2K3.pro`:

```sh
qmake-qt5 OpenRPGMaker2K3.pro
mingw32-make
```

(The MSYS2 package installs the executable under the name `qmake-qt5` and
not `qmake`, to avoid any conflict with a Qt6 installation in parallel.)

- The complete build (editor + 7 import plugins) usually takes between 10
  and 25 minutes depending on the machine.
- In case of a build error, copy the full error message displayed in the
  terminal — it is what you will need to provide to get help (open an issue
  on the project's GitHub repository).
- At the end, the `OpenRPGMaker2K3.exe` executable is created at the root of
  the project (where `OpenRPGMaker2K3.pro` is).
- The `openrpgmaker.ico` icon is embedded in the executable (`RC_ICONS` in
  `src/editor/editor.pro`). If the Windows explorer still shows a generic
  icon, it may be its icon cache: moving or renaming the file, or restarting
  the explorer, refreshes it.
- The executable is large (about 300 MB) because it contains the debugging
  information (`CONFIG += debug` in `editor.pro`). To reduce it, you can run
  `strip OpenRPGMaker2K3.exe`, which removes this information (optional, to
  be done on the distribution copy).

**Known build errors already fixed in this fork**: the versions of this
repository already include the fixes needed to build cleanly with MSYS2
(disabling the `UNICODE` macros that are incompatible with the embedded XML
library, in all the `.pro` files of the project and of the plugins). If you
start from an older version of the code and get an error such as
`cannot convert 'const char [...]' to 'const wchar_t*'`, see the "Common
problems" section at the end of the guide.

## Step 6 — Make the executable standalone (deployment)

`OpenRPGMaker2K3.exe`, as built, depends on many DLLs that are in the MSYS2
environment but are not installed on a "normal" Windows. To distribute or
run the program outside the MSYS2 terminal (a normal double-click from the
Windows explorer), these DLLs have to be gathered next to the executable.

**This step was tested under real conditions, and the method below covers
the whole dependency chain correctly** (including the indirect SDL2_mixer
dependencies for playing various audio formats, which are not always
detected in a single pass).

1. Create a distribution folder and copy the executable and the project
   data into it:
   ```sh
   cd /c/openrpgmaker2k3-0.2.5-source   # the folder that contains OpenRPGMaker2K3.exe
   mkdir -p /c/openrpgmaker2k3-dist
   cp OpenRPGMaker2K3.exe /c/openrpgmaker2k3-dist/
   cp -r data /c/openrpgmaker2k3-dist/
   cd /c/openrpgmaker2k3-dist
   ```
   ⚠️ These commands use relative paths: run them **from the sources
   folder** (the one where you ran `mingw32-make`). Do not copy the `$` or
   the `~` of the terminal prompt, only the commands.

2. Copy the Qt plugins that are essential at startup (without the
   "platforms" plugin, the application cannot be displayed at all, even if
   all the DLLs are present):
   ```sh
   mkdir -p platforms imageformats
   cp /mingw64/share/qt5/plugins/platforms/qwindows.dll platforms/
   cp /mingw64/share/qt5/plugins/imageformats/*.dll imageformats/
   ```

3. Automatically copy **all** the necessary DLLs, resolving the complete
   dependency chain (the executable, the import plugins and the DLLs
   already copied can themselves depend on other DLLs):
   ```sh
   prev_count=-1
   count=0
   while [ "$count" -ne "$prev_count" ]; do
     prev_count=$count
     for f in *.exe *.dll data/importers64/*.dll platforms/*.dll imageformats/*.dll; do
       [ -f "$f" ] && ldd "$f" 2>/dev/null
     done | grep "=> /mingw64/bin" | awk '{print $3}' | sort -u | xargs -I{} cp -n {} /c/openrpgmaker2k3-dist/
     count=$(ls *.dll 2>/dev/null | wc -l)
   done
   echo "Terminé : $count DLL au total à la racine du dossier."
   ```
   This loop restarts the analysis as long as new DLLs are found — it stops
   automatically once nothing new appears, however deep the dependency chain
   is.

4. **Test**: from the Windows explorer (not the MSYS2 terminal), double-click
   `OpenRPGMaker2K3.exe` in `C:\openrpgmaker2k3-dist`. The application must
   start and display normally.

   If a message still reports a missing DLL (rare after step 3, but
   possible if a new component is added to the project later), note its
   exact name and simply run the loop of step 3 again — if the DLL does
   exist in `/mingw64/bin`, it will be found and copied as soon as a file
   already in the folder explicitly depends on it.

## User folder and migration

At first launch, Open RPG Maker 2K3 creates (or uses) the `.OpenRPGMaker2K3`
folder in your Windows user folder (for example
`C:\Users\<you>\.OpenRPGMaker2K3`). If an old `.OpenRPGMaker` folder
exists and the new one does not exist yet, it is **renamed automatically**:
your projects and settings are kept.

## Common problems

**`qmake: command not found`**
→ You are not in the **"MSYS2 MinGW x64"** terminal (check with
`echo $MSYSTEM`, which must display `MINGW64`), or step 3 failed. Run step
3 again. Use `qmake-qt5` and not `qmake` (see step 5).

**Error mentioning `QtWebKit` or `QtWebKitWidgets` not found**
→ The `mingw-w64-x86_64-qtwebkit` package was not installed correctly. Run:
```sh
pacman -S mingw-w64-x86_64-qtwebkit
```

**Build error `cannot convert 'const char [...]' to 'const wchar_t*'` in
`xmlParser.h` or a file using it**
→ Qt/MinGW enables the `UNICODE`/`_UNICODE` macros by default for Windows
builds, which switches the project's embedded XML library to "wide
characters" mode (`wchar_t`), incompatible with the rest of the code, which
uses classic strings everywhere. This fork already disables these macros in
all the `.pro` files of the project (`DEFINES -= UNICODE _UNICODE` in a
`win32 { }` block). If the error appears anyway, check that this line is
present in `src/editor/editor.pro` **and** in the 8 `.pro` files of the
`src/editor/importers/*/` folder, then delete all the existing `Makefile`
files and run `qmake-qt5` + `mingw32-make` again from scratch.

**`-bash: /home/<user>: Is a directory`** (or `/c/Users/...`)
→ A `~` (or a `$`) of the terminal prompt was copied at the start of the
line: Git Bash replaces `~` with your home folder and tries to run it. Type
the command again without that character.

**`cp: cannot stat 'OpenRPGMaker2K3.exe': No such file or directory`**
→ You are not in the sources folder. Go back, with `cd`, to the folder where
you ran `mingw32-make` (the one that contains `OpenRPGMaker2K3.exe`), check
with `ls OpenRPGMaker2K3.exe`, then run the commands again.

**The executable starts in the MSYS2 terminal but not from the Windows
explorer ("DLL not found")**
→ DLLs are missing next to the executable: go through step 6 again in its
entirety, in particular the loop of step 6.3, which covers the whole
dependency chain.

**"This application failed to start because no Qt platform plugin could be
initialized"**
→ The `platforms/` folder with `qwindows.dll` is missing next to the
executable (step 6.2). It is a different error from a missing DLL: even
with all the DLLs present, Qt needs this plugin to know how to display a
window under Windows.

**The build is very slow or seems stuck**
→ Normal for the first complete build (hundreds of files). Be patient; if
the terminal really shows nothing anymore for more than 10 minutes with no
disk activity at all, interrupt with `Ctrl+C` and run `mingw32-make` again
(the build will resume where it stopped).

## For future updates of the project

If the source code evolves (new fixes published on GitHub):
```sh
cd /c/openrpgmaker2k3-src   # or the location chosen in step 4
git pull
qmake-qt5 OpenRPGMaker2K3.pro
mingw32-make
```
Then copy the new `OpenRPGMaker2K3.exe` over the one in the distribution
folder (step 6, point 1) — there is no need to redo steps 6.2 and 6.3 if
the dependencies (DLLs) have not changed in the meantime.
