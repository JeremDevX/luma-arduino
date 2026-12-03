# Luma Arduino

Programme ESP32-C3 Mini pour une matrice RGB WS2812B de 32 × 8 (256 LED), avec simulateur OBD pour macOS.

## Installation

1. Ouvrir [LumaESP32.ino](LumaESP32/LumaESP32.ino) dans Arduino IDE. Garder les fichiers `.h` dans le même dossier. Installer la bibliothèque **Adafruit NeoPixel**, sélectionner **ESP32C3 Dev Module** et activer **USB CDC On Boot** pour la connexion USB native.
2. Relier **GPIO4** à **DIN**. Utiliser un convertisseur **74AHCT125** si la matrice exige un signal 5 V ou si sa version est inconnue. Alimenter l’ESP32 par USB-C et la matrice par son alimentation 5 V. Relier **V−** aux **GND** de l’ESP32 et de la matrice. Protéger le fil **+5 V** par un fusible adapté au courant et au câblage.
3. Téléverser le programme puis connecter la version WS2812B de Luma sur iPhone. À faible luminosité, afficher un L dans le coin supérieur gauche pour vérifier l’orientation.

Le programme suppose un zigzag par colonnes, avec la première LED en haut à gauche et un ordre de couleur GRB. Les réglages `MATRICE_PAR_COLONNES`, `DIN_A_DROITE` et `DIN_EN_BAS` sont en haut du programme.

Compilation ESP32-C3 et tests du moteur réussis. L’ordre des LED et le rendu restent à vérifier sur le montage.

## Dessins RGB et mode 256 couleurs

Mettre à jour le programme ESP32 et le client Luma iOS ou web. Les anciennes commandes Bluetooth restent compatibles. Pour le dessin multicolore et le mode **256 couleurs**, le client détecte la caractéristique `7A2F0022-CB86-4B6D-8F78-38D24B9E1940` dans le service Luma existant.

Le client envoie la luminosité avec la commande `0x0A` sur la caractéristique habituelle, puis envoie chaque fragment RGB avec acquittement sur la nouvelle caractéristique. Chaque fragment contient `0x22`, un décalage d’octet sur deux octets en ordre faible d’abord, puis 1 à 17 octets de données. Le flux contient 768 octets (rouge, vert et bleu pour chaque LED), de gauche à droite et de haut en bas. Le noir éteint une LED.

Un décalage de zéro démarre une nouvelle image. L’ESP32 applique la luminosité et affiche les 256 pixels ensemble lorsque tous les fragments sont reçus dans l’ordre. Le panneau garde l’image affichée si le transfert est interrompu. À 0 % la matrice est éteinte. Les 256 valeurs RGB du mode restent distinctes à partir de 3 % après l’arrondi de luminosité du firmware.

## Simulateur OBD

Sur Mac, ouvrir `OBDSimulator/LancerSimulateur.command`. Sur le même réseau Wi-Fi, saisir dans Luma l’adresse indiquée par le simulateur et régler le régime dans le navigateur. Utiliser seulement un réseau local de confiance : la connexion OBD n’est pas authentifiée. Ce simulateur ne lit pas les données d’un véhicule.

[Application iOS Luma](https://github.com/JeremDevX/luma-ios)
