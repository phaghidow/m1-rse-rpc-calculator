# Aide-mémoire

Ces commandes s'exécutent dans Debian, Ubuntu ou WSL, depuis le répertoire `rpc-calc`.

## Installation

```bash
sudo apt update
sudo apt install -y build-essential make rpcbind libtirpc-dev rpcsvc-proto
```

## Compilation

```bash
make -f Makefile.calculator
```

## Démarrage

Dans un premier terminal :

```bash
sudo service rpcbind start
./calculator_server
```

Dans un deuxième terminal :

```bash
./calculator_client localhost
```

Pour joindre un autre serveur, remplacez `localhost` par son nom d'hôte ou son adresse IP. Choisissez une opération de `1` à `7` ; `0` permet de quitter.

## Nettoyage

```bash
make -f Makefile.calculator clean
```

Pour la présentation du projet, son architecture et ses explications détaillées, consultez le [README](README.md).
