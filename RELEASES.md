# Versions et releases / Versions and releases

> 🇫🇷 Procédure répétable pour changer de version et publier les packages sur
> GitHub Releases.
>
> 🇬🇧 Repeatable procedure for changing the version and publishing packages on
> GitHub Releases.

La version du programme est **`major.minor.patch`**, par exemple **0.5.0**.
Elle est définie une seule fois dans **`VERSION.pri`** :

```qmake
PROJECT_VERSION = 0.5.0
```

L'éditeur, le plugin d'import et les scripts de tests lisent cette valeur.
Ne pas modifier à la main les `DEFINES` des fichiers `.pro`.

The program version uses **`major.minor.patch`**, for example **0.5.0**. It is
defined once in **`VERSION.pri`**:

```qmake
PROJECT_VERSION = 0.5.0
```

The editor, importer plugin and test scripts read this value. Do not edit the
`DEFINES` in the `.pro` files manually.

---

## 🇫🇷 Français — checklist de release

### 1. Changer le numéro de version

1. Mettre à jour `PROJECT_VERSION` dans `VERSION.pri`.
2. Mettre à jour le numéro courant dans `README.md` et ajouter une entrée
   d'historique résumant toutes les modifications depuis la version
   précédente.
3. Modifier `src/editor/images/splashScreen.png` pour afficher le nouveau
   numéro. Conserver les crédits et le format de l'image d'origine.
4. Rechercher les anciennes valeurs pour vérifier qu'elles ne sont plus que
   des références historiques :

   ```sh
   git grep -n '0\.2\.5' -- . ':!data/translations/*.ts'
   ```

   Les mentions dans l'historique 0.2.5 et les crédits de l'image peuvent
   rester; les chaînes de version courante ne doivent plus contenir l'ancienne
   valeur.

### 2. Valider le code et les traductions

```sh
python3 tests/check_translations.py
mkdir -p build
cd build
qmake6 ../OpenRPGMaker2K3.pro
make -j4
cd ..
export QT_QPA_PLATFORM=offscreen
bash tests/run_randommap_tests.sh build
bash tests/run_importer_tests.sh build
bash tests/run_engine_tests.sh
bash tests/run_ui_tests.sh build
./OpenRPGMaker2K3Engine --check data/xmlfiles
JOBS=4 bash tests/run_sanitizer_tests.sh build-sanitizer
```

Si des chaînes ont été ajoutées ou modifiées, régénérer le catalogue `.ts`,
le traduire, le compiler en `.qm` avec `lrelease`, puis relancer
`tests/check_translations.py`.

### 3. Créer le tag et la release GitHub

1. Committer les changements intentionnels sur `main` et pousser.
2. Créer et pousser le tag `v<version>` (par exemple `v0.5.0`) :

   ```sh
   git tag -a v0.5.0 -m "Open RPG Maker 2K3 0.5.0"
   git push origin v0.5.0
   ```

3. Le workflow **`.github/workflows/release.yml`** est déclenché par le tag.
   Il compile et teste Linux, Windows et macOS, crée les archives avec
   `scripts/package_release.sh`, puis les dépose sur la release GitHub du
   tag. La release est visible sur
   <https://github.com/Squallgofsc/openrpgmaker2K3/releases>.
4. Si le workflow ne peut pas être activé, vérifier que GitHub Actions est
   autorisé pour le dépôt et que le token a la permission `contents: write`.
   Ne pas contourner un refus de permission avec un autre dépôt ou des
   identifiants.
5. Vérifier que la release contient les trois assets :

   - `openrpgmaker2k3-<version>-linux-x86_64.tar.gz`
   - `openrpgmaker2k3-<version>-windows-x86_64.zip`
   - `openrpgmaker2k3-<version>-macos-<architecture>.tar.gz`

### 4. Publication manuelle de secours

Si les builds ont été faits sur les machines correspondantes, les packages
peuvent être déposés sans le workflow :

```sh
gh release create v0.5.0 \
  dist/openrpgmaker2k3-0.5.0-linux-x86_64.tar.gz \
  dist/openrpgmaker2k3-0.5.0-windows-x86_64.zip \
  dist/openrpgmaker2k3-0.5.0-macos-x86_64.tar.gz \
  --title "Open RPG Maker 2K3 0.5.0" \
  --notes "Voir README.md, section Historique des corrections."
```

Utiliser `--clobber` seulement avec `gh release upload` pour remplacer un
asset existant. Ne pas créer de release sans avoir réellement produit et
testé les packages annoncés.

---

## 🇬🇧 English — release checklist

### 1. Change the version number

1. Update `PROJECT_VERSION` in `VERSION.pri`.
2. Update the current version in `README.md` and add a history entry
   summarizing all changes since the previous version.
3. Modify `src/editor/images/splashScreen.png` to display the new number.
   Keep the original credits and image format.
4. Search for old values and verify that they are now only historical
   references:

   ```sh
   git grep -n '0\.2\.5' -- . ':!data/translations/*.ts'
   ```

   Mentions in the 0.2.5 history and image credits may remain; current-version
   strings must no longer contain the old value.

### 2. Validate code and translations

```sh
python3 tests/check_translations.py
mkdir -p build
cd build
qmake6 ../OpenRPGMaker2K3.pro
make -j4
cd ..
export QT_QPA_PLATFORM=offscreen
bash tests/run_randommap_tests.sh build
bash tests/run_importer_tests.sh build
bash tests/run_engine_tests.sh
bash tests/run_ui_tests.sh build
./OpenRPGMaker2K3Engine --check data/xmlfiles
JOBS=4 bash tests/run_sanitizer_tests.sh build-sanitizer
```

If strings were added or changed, regenerate the `.ts` catalog, translate it,
compile it to `.qm` with `lrelease`, then rerun `tests/check_translations.py`.

### 3. Create the GitHub tag and release

1. Commit the intended changes on `main` and push.
2. Create and push the `v<version>` tag (for example `v0.5.0`):

   ```sh
   git tag -a v0.5.0 -m "Open RPG Maker 2K3 0.5.0"
   git push origin v0.5.0
   ```

3. The **`.github/workflows/release.yml`** workflow is triggered by the tag.
   It builds and tests Linux, Windows and macOS, creates archives with
   `scripts/package_release.sh`, and uploads them to the GitHub release for
   the tag. The release is visible at
   <https://github.com/Squallgofsc/openrpgmaker2K3/releases>.
4. If the workflow cannot be enabled, check that GitHub Actions is allowed
   for the repository and that the token has `contents: write` permission.
   Do not bypass a permission refusal with another repository or credentials.
5. Verify that the release contains the three assets:

   - `openrpgmaker2k3-<version>-linux-x86_64.tar.gz`
   - `openrpgmaker2k3-<version>-windows-x86_64.zip`
   - `openrpgmaker2k3-<version>-macos-<architecture>.tar.gz`

### 4. Manual fallback publication

If builds were made on the corresponding machines, packages can be uploaded
without the workflow:

```sh
gh release create v0.5.0 \
  dist/openrpgmaker2k3-0.5.0-linux-x86_64.tar.gz \
  dist/openrpgmaker2k3-0.5.0-windows-x86_64.zip \
  dist/openrpgmaker2k3-0.5.0-macos-x86_64.tar.gz \
  --title "Open RPG Maker 2K3 0.5.0" \
  --notes "See README.md, History of corrections section."
```

Use `--clobber` only with `gh release upload` to replace an existing asset.
Never create a release without actually producing and testing the announced
packages.
