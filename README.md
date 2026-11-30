<div align="center">

# Calculatrice distribuée avec Sun RPC

**Une application client–serveur en C pour découvrir les appels de procédures distantes**

Projet universitaire · **M1-RSE** · Faculty of Science<br>
Module **Systems & Network Administration**

[![Langage](https://img.shields.io/badge/langage-C-00599C?logo=c)](https://en.cppreference.com/w/c)
[![RPC](https://img.shields.io/badge/protocole-ONC%20RPC-386CB0)](https://www.rfc-editor.org/rfc/rfc5531)
[![Transport](https://img.shields.io/badge/transport-UDP%20%7C%20TCP-176B87)](#architecture)
[![Plateforme cible](https://img.shields.io/badge/cible-Debian%20%7C%20Ubuntu%20%7C%20WSL-A81D33?logo=debian)](#pr%C3%A9requis)

</div>

---

## Présentation

Ce travail pratique met en œuvre une calculatrice distribuée en **C** avec **ONC RPC** (également appelé Sun RPC). Un programme client envoie une opération et ses opérandes à un serveur ; le serveur exécute le calcul et renvoie un résultat numérique. Les deux programmes peuvent fonctionner sur la même machine ou sur deux machines joignables par le réseau.

L'interface RPC est décrite dans `calculator.x`. `rpcgen` génère à partir de cette description les déclarations, les procédures de souche, le répartiteur serveur et les fonctions de sérialisation XDR. Le projet illustre ainsi le chemin complet d'un appel distant, de l'interface déclarative au résultat affiché.

> **Contexte pédagogique** — M1-RSE, Faculty of Science, module *Systems & Network Administration*. Le dépôt contient l'implémentation et une documentation de réalisation inspirée du sujet fourni avec le TP ; le PDF pédagogique original n'est pas redistribué ici.

## Architecture

![Diagramme de l’architecture client–serveur RPC](docs/images/rpc-architecture.svg)

Le client utilise UDP pour ses appels (`clnt_create(..., "udp")`). Le serveur généré par `rpcgen` enregistre le programme auprès de `rpcbind` sur UDP et TCP ; il peut donc recevoir les requêtes sur ces transports. Le client et le serveur s'appuient sur les stubs RPC et sur XDR pour encoder puis décoder les données échangées.

### Déroulement d'un appel

1. L'utilisateur choisit une opération et saisit un ou deux nombres dans le client.
2. Le stub client (`calculator_clnt.c`) prépare l'appel correspondant à l'identifiant de procédure.
3. XDR sérialise la structure `floatpair` pour le transport.
4. `rpcbind` aide le client à localiser le programme RPC enregistré par le serveur.
5. Le répartiteur (`calculator_svc.c`) sélectionne l'opération et transmet les arguments à son implémentation dans `calculator_server.c`.
6. Le résultat est sérialisé, renvoyé au client, puis affiché.

## Fonctionnalités

| Procédure | Opération | Entrées |
|---|---|---|
| `ADD` | Addition | Deux opérandes |
| `SUB` | Soustraction | Deux opérandes |
| `MUL` | Multiplication | Deux opérandes |
| `DIV` | Division | Deux opérandes ; le diviseur doit être non nul |
| `POW` | Puissance | Base et exposant |
| `MOD` | Modulo flottant (`fmodf`) | Deux opérandes ; le diviseur doit être non nul |
| `SQRT` | Racine carrée | Un radicand positif ou nul |

Le client vérifie les saisies et affiche les erreurs de communication RPC. Les cas mathématiques non valides et les résultats non finis sont signalés au lieu d'être présentés comme des résultats numériques ordinaires.

## Prérequis

Un environnement **Debian ou Ubuntu**, y compris **WSL 2**, avec accès à `apt` :

```bash
sudo apt update
sudo apt install -y build-essential make rpcbind libtirpc-dev rpcsvc-proto
```

- `gcc` et `make` compilent le client et le serveur.
- `rpcgen` (fourni par `rpcsvc-proto` sur Debian/Ubuntu) génère les stubs RPC.
- `libtirpc-dev` fournit l'implémentation RPC et XDR utilisée par le programme.
- `rpcbind` fournit le service d'enregistrement et de découverte RPC.

## Compilation et démarrage

Depuis le répertoire du projet (`rpc-calc/`) :

```bash
make -f Makefile.calculator
```

Le Makefile relie les exécutables avec `libtirpc` et `libm`. Ouvrez deux terminaux.

**Terminal 1 — démarrer le service**

```bash
sudo service rpcbind start
./calculator_server
```

Laissez le serveur fonctionner pendant l'utilisation du client.

**Terminal 2 — lancer le client local**

```bash
./calculator_client localhost
```

Pour joindre un serveur distant, remplacez `localhost` par son nom d'hôte ou son adresse IP. Le réseau doit autoriser les communications RPC ; `rpcbind` doit être en fonctionnement sur le serveur.

### Exemple d'utilisation

```text
=== Calculatrice RPC ===
1. Addition (+)
2. Soustraction (-)
3. Multiplication (*)
4. Division (/)
5. Puissance (^)
6. Modulo (%)
7. Racine carree (s)
0. Quitter
Votre choix: 1
Entrez deux operandes: 5 3
Result: 8.00
```

Pour quitter, sélectionnez `0`. Pour supprimer les fichiers produits lors de la compilation :

```bash
make -f Makefile.calculator clean
```

## Structure du dépôt

```text
rpc-calc/
├── calculator.x          # Contrat RPC : programme, version et procédures
├── calculator.h          # Types et déclarations générés par rpcgen
├── calculator_client.c   # Interface interactive et appels RPC
├── calculator_clnt.c     # Stub client généré par rpcgen
├── calculator_server.c   # Implémentation des opérations mathématiques
├── calculator_svc.c      # Répartiteur et démarrage du serveur générés
├── calculator_xdr.c      # Sérialisation XDR générée
├── Makefile.calculator   # Règles de génération et de compilation
├── commande.md           # Aide-mémoire des commandes
└── docs/
    └── images/
        └── rpc-architecture.svg
```

Les fichiers `calculator.h`, `calculator_clnt.c`, `calculator_svc.c` et `calculator_xdr.c` sont générés par `rpcgen` à partir de `calculator.x`. `calculator_client.c` et `calculator_server.c` contiennent le code applicatif.

## Concepts abordés

- Modèle client–serveur et invocation d'une procédure à distance.
- Description d'un contrat réseau dans un fichier `.x` et identifiants de programme, version et procédure.
- Génération de stubs et de répartiteurs avec `rpcgen`.
- Représentation portable des données avec **External Data Representation (XDR)**.
- Découverte du service avec `rpcbind` et transport réseau.
- Compilation et édition de liens en C avec `libtirpc` et la bibliothèque mathématique.
- Vérification des arguments, gestion des erreurs de transport et cas limites arithmétiques.

## Limites et pistes d'évolution

Cette application est un exercice de laboratoire, et non un service de calcul durci pour la production. Une suite de travaux possibles :

- Ajouter des tests automatisés pour chaque procédure et ses cas limites.
- Ajouter des contrôles de délai, une meilleure configuration du serveur et des messages de journalisation.
- Étudier les différences de configuration et de comportement entre UDP et TCP.
- Étendre l'interface avec une structure de réponse contenant un statut d'erreur explicite.
- Évaluer les risques d'exposer RPC à des réseaux non fiables et restreindre l'accès au service.

## Références

- Sujet du travail pratique : *Lab1-Part2 (RPC)*, fourni dans le cadre du module. Il guide la documentation de ce dépôt, mais son PDF n'est pas inclus.
- IETF, [RFC 5531 — RPC: Remote Procedure Call Protocol Specification Version 2](https://www.rfc-editor.org/rfc/rfc5531).
- IETF, [RFC 4506 — XDR: External Data Representation Standard](https://www.rfc-editor.org/rfc/rfc4506).
- Manuel GNU, [`rpcgen`](https://sourceware.org/glibc/manual/latest/html_node/RPC-Protocols.html).

## Licence

Ce projet est distribué sous la licence **MIT** ; consultez le fichier [LICENSE](LICENSE). Cette licence open source permissive autorise l'utilisation, la modification et la redistribution, à condition de conserver l'avis de droit d'auteur et le texte de la licence. Pour un travail académique, veuillez également citer l'auteur et référencer ce dépôt.
