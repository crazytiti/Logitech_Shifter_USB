# Logitech Shifter / Pedals USB — Adaptateur Arduino Pro Micro
Code et schéma manuel, description github par IA, relue manuellement.

Adaptateur USB maison qui permet d'utiliser **séparément du volant** le shifter et les pédales Logitech (G25 / G27 / G29), avec en bonus une **button box** (8 boutons + 1 potentiomètre) sur la même carte.

Basé sur le travail d'Armandoiglesias (2018) et de Jason Duncan, adapté et étendu par crazytiti (2026).

## Ce que ça fait

- **Shifter H Logitech** → 7 boutons : 6 rapports + marche arrière (engagée uniquement en position 6e + contacteur de verrouillage).
- **Pédales Logitech** → 3 axes analogiques : gaz, embrayage, frein.
- **Button box** → 8 boutons + 1 potentiomètre (axe X).

Le tout émule un seul joystick USB : 15 boutons et 4 axes.

## Schéma de câblage

![Schéma de câblage](schema-cablage.jpg)

Projet Cirkit Designer : <https://app.cirkitdesigner.com/project/43353de2-c23a-4920-a5e0-9941c18ebd84>
(fichier `schema-cablage.ckt` inclus)

### Broches de l'Arduino Pro Micro

| Broche Pro Micro | Fonction | Raccordement |
|---|---|---|
| A0 | Axe X du shifter | DB9 mâle shifter, broche 4 |
| A1 | Axe Y du shifter | DB9 mâle shifter, broche 8 |
| D2 | Contacteur marche arrière | DB9 mâle shifter, broche 2 |
| A2 | Gaz | DB9 femelle pédales, broche 2 |
| A3 | Embrayage | DB9 femelle pédales, broche 4 |
| A10 (pin 10) | Frein | DB9 femelle pédales, broche 3 |
| A9 (pin 9) | Curseur du potentiomètre | Button box, broche du milieu du potard |
| D8 | Bouton n°8 | Button box → GND |
| D0 | Bouton n°9 | Button box → GND |
| D1 | Bouton n°10 | Button box → GND |
| D3 | Bouton n°11 | Button box → GND |
| D4 | Bouton n°12 | Button box → GND |
| D5 | Bouton n°13 | Button box → GND |
| D6 | Bouton n°14 | Button box → GND |
| D7 | Bouton n°15 | Button box → GND |
| VCC | +5 V | Shifter broches 3 et 7 · Pédales broche 9 · Potentiomètre (1 côté) |
| GND | Masse | Shifter broche 9 · Pédales broche 1 · Potentiomètre (autre côté) · commun des 8 boutons |

### Connecteurs DB9

**Pédales (DB9 femelle)**

| Broche | Signal |
|---|---|
| 1 | GND |
| 2 | Gaz |
| 3 | Frein |
| 4 | Embrayage |
| 9 | +5 V |

**Shifter (DB9 mâle)**

| Broche | Signal |
|---|---|
| 2 | Contacteur marche arrière |
| 3 | +5 V |
| 4 | Axe X |
| 7 | +5 V |
| 8 | Axe Y |
| 9 | GND |

### Button box

- 8 boutons poussoirs normalement ouverts, chacun entre une broche digitale (D8, D0, D1, D3, D4, D5, D6, D7) et GND — les résistances de pull-up internes sont activées dans le code.
- 1 potentiomètre : les deux extrémités entre VCC et GND, le curseur sur A9.

## Mapping du joystick USB

| Élément | Mapping |
|---|---|
| Boutons 1 à 6 | Rapports 1 à 6 du shifter |
| Bouton 7 | Marche arrière |
| Boutons 8 à 15 | Button box (D8, D0, D1, D3, D4, D5, D6, D7) |
| Axe X | Potentiomètre de la button box |
| Axe Y | Gaz |
| Axe Z | Embrayage |
| Axe Rx | Frein |

## Matériel

- Arduino Pro Micro (ATmega32U4, 5 V / 16 MHz)
- 1 connecteur DB9 mâle (shifter) et 1 DB9 femelle (pédales) — ou câbles d'origine récupérés
- 8 boutons poussoirs
- 1 potentiomètre (10 kΩ recommandé)
- Fils, plaque à souder / prototypage

## Boîtier imprimé en 3D

![Aperçu 3D de la button box](button-box-3d.jpg)

La button box est conçue pour être imprimée en 3D : façade avant inclinée (rouge sur l'aperçu) qui accueille les 8 boutons poussoirs et le potentiomètre, corps arrière (bleu) qui sert de boîtier pour l'électronique et l'Arduino, plus deux pattes de fixations pour le modele de volant https://www.printables.com/model/1260380-directforce-wheel-direct-drive-steering-wheel-hove.

Dispo également sur printable https://www.printables.com/model/1979872-ffb-wheel-pedals-shifter-button-box-for-logitech-g

Les trois fichiers STL fournis :

| Fichier STL | Dimensions (mm) | Rôle |
|---|---|---|
| `box-av.stl` | 80 × 47 × 81 | Façade avant inclinée : 8 boutons + potentiomètre |
| `BB2.stl` | 119 × 52 × 47 | Corps / boîtier arrière avec patte de fixation |
| `db9-socket.stl` | 35 × 3 × 13,5 | Support / embase pour connecteur DB9 |

## Fichiers du dépôt

| Fichier | Description |
|---|---|
| `Logitech_Shifter_USB.ino` | Code Arduino (croquis) |
| `schema-cablage.jpg` | Schéma de câblage complet |
| `schema-cablage.ckt` | Projet Cirkit Designer (importable dans Cirkit Designer) |
| `Cirkit Designer IDE.url` | Raccourci vers le projet Cirkit Designer en ligne |
| `arduino pro micro pinout.png` | Pinout de référence de l'Arduino Pro Micro |
| `ArduinoJoystickLibrary-master.zip` | Bibliothèque Joystick requise (à installer dans l'IDE Arduino) |
| `BB2.stl`, `box-av.stl`, `db9-socket.stl` | Pièces imprimées en 3D (boîtier / façade / support DB9) |
| `button-box-3d.jpg` | Aperçu 3D du boîtier de la button box |

## Installation

1. Installer l'IDE Arduino et le support de carte **Arduino AVR Boards** (Arduino Micro / Leonardo).
2. Installer la bibliothèque Joystick : dans l'IDE, *Croquis → Inclure une bibliothèque → Ajouter la bibliothèque .ZIP…* puis choisir `ArduinoJoystickLibrary-master.zip` (ou l'installer depuis [MHeironimus/ArduinoJoystickLibrary](https://github.com/MHeironimus/ArduinoJoystickLibrary)).
3. Câbler selon le schéma.
4. Ouvrir `Logitech_Shifter_USB.ino`, sélectionner la carte **Arduino Micro** (ou **Leonardo**), puis téléverser.
5. Dans Windows, vérifier le périphérique dans *Paramètres des manettes de jeu* : axes X/Y/Z/Rx et 15 boutons.

## PID / nom USB personnalisé (optionnel)

Pour que l'adaptateur soit reconnu comme un périphérique distinct (et non comme un deuxième « Arduino Micro »), créer une variante de carte dans `boards.txt` :

`%LOCALAPPDATA%\Arduino15\packages\arduino\hardware\avr\<version>\boards.txt`

Dupliquer la section `micro.*`, la renommer `micro_shifter.*` et modifier notamment :

```
micro_shifter.name=Arduino Micro Shifter
micro_shifter.build.pid=0x8038
micro_shifter.build.usb_product="Arduino Shifter"
```

Puis sélectionner la carte **Arduino Micro Shifter** dans l'IDE.

## Réglages du shifter

Les seuils de détection sont définis en tête du code (`HS_XAXIS_12`, `HS_XAXIS_56`, `HS_YAXIS_135`, `HS_YAXIS_246`). En cas de rapports difficiles à passer ou de faux contacts, ajuster ces valeurs selon le shifter utilisé.

## Crédits et licence

- Base : Armandoiglesias (2018) — projet *Logitech Shifter USB*.
- Remerciements : Jason Duncan (*functionreturnfunction*).
- Adaptation, extension button box et documentation : crazytiti (2026).
- Licence (voir en-tête du code) : Attribution-NonCommercial-NoDerivatives 4.0 International.
