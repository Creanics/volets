
# IHM

Écran
Rotary Knob
Boutons :
- BACK
- PUSH
- CONFIRM

# Config

- Attribution des boutons : 
	- BACK (back)
	- CONFIRM (confirm)
	- Fonctionnalités : 
		- Rien (NONE)
		- Ouvrir / Fermer (OPEN_CLOSE)
		- Position Favorite (FAVORITE)
- Position favorite (FAVORITE_POSITION)
- Temps allumage écran (screenTime)
- Temps ouverture menu (menuTime)
- Temps y pour x degrés (degreeTime)

## Config Usine

```
Config factoryConfig = {
  { TYPE_BTNACTION, 1, { .btnAction = OPEN_CLOSE } }, // back
  { TYPE_BTNACTION, 1, { .btnAction = MENU } },       // push
  { TYPE_BTNACTION, 1, { .btnAction = FAVORITE_POSITION } },  // confirm
  { TYPE_INT_ARRAY, 2, { .values = { 15, 15 } } },    // favorite_position
  { TYPE_INT,       1, { .value = 30000 } },          // screenTime
  { TYPE_INT,       1, { .value = 10000 } },          // menuTime
  { TYPE_INT_ARRAY, 2, { .values = { 1, 2000 } } }    // degreeTime
};
```

# Infos envoyées
## IHM => ARDUINO

- Modification position favorite
- Commande ouverture / fermeture COMPLET
- Commande position favorite
- Assignation boutons (BACK / CONFIRM)
- Remise à zéro de la config
- Changement temps de calcul de déplacement (degreeTime)
- Changement durée allumage écran (screenTime)
- Changement durée allumage menu (menuTime)

## ARDUINO => IHM

- Volets Ouverts / fermé
- Position
	Ligne bas écran pour chaque volet + valeur dans l'angle supérieur
