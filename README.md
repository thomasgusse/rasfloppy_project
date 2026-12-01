# Rasfloppy

Faire jouer une mélodie MIDI par un lecteur de disquette avec un Raspberry Pi.

## Fichiers principaux

| Fichier | Rôle |
|---|---|
| `main.c` | Charge `ashley.mid` et joue les notes en boucle |
| `read_smf.cpp / .h` | Lecture du fichier MIDI et stockage des notes |
| `floppy_driver.c / .h` | Pilotage de la tête du lecteur (broches STEP et DIR) |
| `timer.h / timer.o` | Timer fourni pour le Raspberry Pi |
| `sim/` | Faux WiringPi et timer pour la simulation sur PC |

Le parseur vise les mélodies **monophoniques**. Il stocke la fréquence en hertz
et la durée en microsecondes. Le nom du fichier est actuellement fixé à
`ashley.mid` dans `main.c` : le fichier doit donc se trouver dans le dossier
depuis lequel le programme est lancé.

## Sur le Raspberry Pi

Depuis le dossier du projet, avec WiringPi et le fichier `timer.o` fournis :

```bash
make
sudo ./rasfloppy
```

Le programme répète la mélodie jusqu'à son arrêt avec `Ctrl+C`.
Pour nettoyer puis recompiler :

```bash
make clean
make
```

`make clean` ne supprime pas `timer.o`, qui est fourni séparément.

## Simulation sur PC

Depuis le dossier du projet :

```bash
make sim
timeout -s INT 10 ./rasfloppy_sim
python3 sim/analyse.py steps.log
```

`make sim` compile le programme avec les faux composants définis dans `sim/`.
Comme la mélodie est jouée en boucle, `timeout` l'interrompt après 10 secondes (peut être modifié)
et la simulation écrit `steps.log`. La durée passée à `timeout` est une durée
maximale : elle n'allonge pas un programme qui se terminerait de lui-même.

Le script `sim/analyse.py` estime les fréquences et positions à partir des pas
simulés, puis crée `sortie.wav`. Cette analyse est approximative : des notes
consécutives de même fréquence peuvent apparaître comme une seule plage.
Remplace `50` par la durée de simulation souhaitée.

> Sur PC, utilisez `make sim` plutôt que `make` : la cible matérielle requiert
> WiringPi et `timer.o` pour Raspberry Pi.

## À propos du projet

La simulation et ce README ont été réalisés avec l'aide d'une IA générative ; l'objectif
du projet est de se concentrer sur la lecture de musique avec un lecteur de
disquette.
