# ♟️ Jeu d'Échecs — Qt/C++

Un jeu d'échecs graphique développé en **C++ avec Qt 6**, jouable en mode **Joueur vs IA**.  
Projet académique réalisé dans le cadre du cursus Génie Logiciel à **ESISA Fès**.

---

## 📸 Aperçu

> *(Ajoute une capture d'écran de ton application ici)*  
> `![Aperçu du jeu](screenshot.png)`

---

## ✨ Fonctionnalités

- ♟️ Plateau d'échecs 8×8 entièrement graphique
- 🎯 Surbrillance des coups valides au clic (cercle vert = déplacement libre, rouge = capture)
- 🤖 Intelligence artificielle pour les pièces noires
- ✅ Validation complète des mouvements pour chaque pièce
- 🔒 Détection de l'échec au roi, échec et mat, et pat
- 🔵 Sélection visuelle de la pièce active (bordure bleue)
- 🔄 Changement de sélection en cours de jeu

---

## 🗂️ Structure du projet

```
graphique_chess/
│
├── main.cpp              # Point d'entrée de l'application
├── mainwindow.h          # Déclaration de la fenêtre principale
├── mainwindow.cpp        # Logique de l'interface et gestion des clics
├── plateau.h             # Déclaration du moteur de jeu
├── plateau.cpp           # Moteur d'échecs (règles, IA, validation)
├── mainwindow.ui         # Interface Qt Designer
├── ressources.qrc        # Fichier de ressources (icônes SVG)
├── CMakeLists.txt        # Configuration de compilation CMake
│
└── images/
    ├── pion_blanc.svg
    ├── pion_noir.svg
    ├── tour_blanc.svg
    ├── tour_noir.svg
    ├── cavalier_blanc.svg
    ├── cavalier_noir.svg
    ├── fou_blanc.svg
    ├── fou_noir.svg
    ├── dame_blanc.svg
    ├── dame_noir.svg
    ├── roi_blanc.svg
    └── roi_noir.svg
```

---

## ⚙️ Prérequis

| Outil | Version recommandée |
|-------|-------------------|
| Qt    | 6.x (MinGW 64-bit) |
| CMake | 3.16 ou supérieur  |
| C++   | Standard 17        |
| IDE   | Qt Creator 11+     |

---

## 🚀 Installation & Compilation

### Avec Qt Creator *(recommandé)*

```bash
# 1. Cloner le dépôt
git clone https://github.com/achrafmoustakime-stack/graphique_chess.git
cd graphique_chess

# 2. Ouvrir le projet dans Qt Creator
#    File → Open File or Project → CMakeLists.txt

# 3. Sélectionner le kit : Desktop Qt 6.x MinGW 64-bit

# 4. Compiler et lancer avec Ctrl+R
```

### Avec VS Code

```bash
# 1. Installer les extensions : CMake Tools + C/C++ (Microsoft)

# 2. Ajouter dans CMakeLists.txt (avant find_package) :
set(CMAKE_PREFIX_PATH "C:/Qt/6.11.1/mingw_64")

# 3. Ctrl+Shift+P → CMake: Configure
# 4. Ctrl+Shift+P → CMake: Build
# 5. Ctrl+Shift+P → CMake: Run Without Debugging
```

### En ligne de commande

```bash
mkdir build && cd build
cmake .. -DCMAKE_PREFIX_PATH="C:/Qt/6.11.1/mingw_64"
cmake --build .
./graphique_chess
```

---

## 🎮 Comment jouer

| Action | Description |
|--------|-------------|
| **1er clic** sur une pièce | Sélectionne la pièce (bordure bleue) |
| **Cases vertes** | Cases où tu peux te déplacer |
| **Cases rouges** | Cases où tu peux capturer une pièce ennemie |
| **2ème clic** sur une case verte/rouge | Effectue le déplacement |
| **Clic sur une autre pièce alliée** | Change la sélection |
| **Clic sur la même case** | Annule la sélection |

> Les **Blancs** jouent en premier. L'**IA** joue automatiquement les **Noirs**.

---

## 🧠 Architecture du moteur de jeu

```
plateau.cpp
│
├── eval_pion()       → Règles du pion (avance, double pas, capture diagonale)
├── eval_tour()       → Règles de la tour (lignes et colonnes)
├── eval_cavalier()   → Règles du cavalier (mouvement en L)
├── eval_fou()        → Règles du fou (diagonales)
├── eval_dame()       → Dame = tour + fou
├── eval_roi()        → Règles du roi (1 case dans toutes les directions)
│
├── roi_en_echec()    → Détecte si un roi est en échec
├── a_mouvement_legal() → Vérifie si un joueur a au moins un coup légal
├── fin_Partie()      → Détecte échec & mat ou pat
│
└── IA
    ├── scanner_Plateau_IA()  → Liste tous les coups possibles des noirs
    ├── evalMovIA()           → Trie les coups par priorité (capture > déplacement)
    └── deplacer_IA()         → Exécute le meilleur coup
```

---

## 🔢 Convention d'encodage des pièces

| Valeur | Pièce blanche | Valeur | Pièce noire |
|--------|--------------|--------|-------------|
| `1`    | Pion         | `-1`   | Pion        |
| `2`    | Tour         | `-2`   | Tour        |
| `3`    | Cavalier     | `-3`   | Cavalier    |
| `4`    | Fou          | `-4`   | Fou         |
| `5`    | Dame         | `-5`   | Dame        |
| `6`    | Roi          | `-6`   | Roi         |
| `0`    | Case vide    |        |             |

---

## 👨‍💻 Auteur

**Achraf Moustakime**  
Étudiant en Génie Logiciel — [ESISA Fès](http://www.esisa.ac.ma), Maroc  
GitHub : [@achrafmoustakime-stack](https://github.com/achrafmoustakime-stack)

---

## 🤝 Collaborateur

**Nabil Zerkan**  
GitHub : [@NabilZerkan](https://github.com/NabilZerkan)

---

## 📄 Licence

Ce projet est réalisé dans un cadre académique.  
Libre d'utilisation pour l'apprentissage et l'éducation.
