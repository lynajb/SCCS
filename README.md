# S.C.C.S. — Smart Cold Chain & Storage Monitoring System

Mini-projet Systèmes Programmables (2GII, ENET'Com Sfax, 2026–2027) — ESP32, framework Arduino, VS Code + PlatformIO + Wokwi.
Auteur : Lina Jbara

Système **simulé** de surveillance d'une chambre froide : il mesure la température de stockage (DS18B20), l'humidité (DHT22), l'état de la porte et la luminosité (LDR), commande un refroidissement simulé (relais) avec hystérésis et signale les anomalies par LED, buzzer et écran LCD. Projet pédagogique : ce n'est pas un dispositif de sécurité réel.

**Simulation Wokwi :** https://wokwi.com/projects/483241897482491905

## Matériel et broches

| Composant | GPIO |
|---|---|
| DS18B20 | 4 |
| DHT22 | 15 |
| Interrupteur de porte (LOW = fermée) | 14 |
| LDR | 34 |
| Potentiomètre (consigne) | 35 |
| Bouton Mute | 13 |
| Relais | 26 |
| Buzzer | 25 |
| LED verte / jaune / rouge | 27 / 33 / 32 |
| LCD I2C 16×2 (SDA / SCL) | 21 / 22 |

![Circuit complet](captures/01.png)

## Organisation du projet

```
include/   alarm.h  controller.h  display.h  sensors.h
src/       alarm.cpp  controller.cpp  display.cpp  main.cpp  sensors.cpp
platformio.ini   diagram.json   wokwi.toml
```

- `sensors` : lecture et validation des capteurs (DS18B20 non bloquant)
- `controller` : états, seuils, hystérésis, temporisations, relais
- `alarm` : LED, buzzer, journal des alertes
- `display` : affichage LCD
- `main.cpp` : initialisation et boucle principale

![Compilation PlatformIO](captures/02.png)
![Arborescence](captures/03.png)

## Règles de fonctionnement

- États (priorité) : **ALARM > DOOR_OPEN > COOLING > NORMAL**
- Seuil de démarrage : consigne du potentiomètre, 4 à 6 °C ; seuil d'arrêt : 2,0 °C
- Alarme température : > 8 °C ; alarme porte : ouverte > 30 s
- Avertissements (sans alarme) : humidité > 85 % (HUM), lumière porte fermée, LDR < 2500 (LUX)
- Mesure DS18B20 invalide (hors −20…60 °C ou capteur absent) : refroidissement coupé, puis ALARM: SENSOR après 10 s

## Scénarios de test

### 1. Fonctionnement normal
DS18B20 à 3,0 °C, porte fermée : NORMAL, LED verte, pas d'alarme.

![07](captures/07.png)

### 2. Température élevée
DS18B20 à 9,0 °C : ALARM: TEMP, LED rouge.

![11](captures/11.png)

### 3. Refroidissement et hystérésis
5,0 °C : COOLING (LED jaune, relais) ; 3,0 °C : toujours COOLING (entre les seuils) ; 2,0 °C : NORMAL ; 4,5 °C : COOLING redémarre.

![04](captures/04.png)
![05](captures/05.png)
![06](captures/06.png)
![08](captures/08.png)

### 4. Porte ouverte
Porte ouverte à 3,0 °C : DOOR OPEN, puis ALARM: DOOR après 30 s.

![15](captures/15.png)
![17](captures/17.png)

### 5. Retour à la normale
7,0 °C : alarme levée, COOLING ; 2,0 °C : NORMAL ; porte refermée : alarme coupée.

![13](captures/13.png)
![14](captures/14.png)
![18](captures/18.png)

### 6. Réactivité
Porte ouverte, température de 3,0 à 5,0 °C avant les 30 s : les mesures et la LED jaune se mettent à jour sans attente.

![16](captures/16.png)

## Innovations démontrées

| Fonction | Test | Captures |
|---|---|---|
| Consigne réglable par potentiomètre | pot à droite : `Setpoint: 6.00`, COOLING à 6,5 °C | 09, 10 |
| Bouton Mute | appui pendant l'alarme : ALARM reste affiché (le son n'est pas visible en capture) | 12 |
| Mesure invalide | DS18B20 à 70 °C : `---`, relais coupé, pas de fausse alarme | 19 |
| Alarme capteur | invalidité maintenue ≈ 10 s : ALARM: SENSOR | 20 |
| Avertissement humidité | DHT22 à 90 % : NORMAL HUM | 21 |
| Avertissement lumière | LDR à 100 lux, porte fermée : NORMAL LUX | 22 |
| Journal des alertes | six alarmes puis commande `l` : 5 lignes, la plus récente d'abord | 23 |

![09](captures/09.png)
![10](captures/10.png)
![12](captures/12.png)
![19](captures/19.png)
![20](captures/20.png)
![21](captures/21.png)
![22](captures/22.png)
![23](captures/23.png)

## Limites

Simulation pédagogique ; seuils propres au scénario ; journal en RAM (perdu au redémarrage) ; pas de MQTT, d'interface web ni de clavier ; le buzzer n'est pas audible dans Wokwi et le LDR simulé est inversé.
