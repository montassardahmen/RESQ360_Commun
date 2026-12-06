# RESQ 360 — Socle commun

Socle de départ partagé pour les cinq membres de l'équipe RESQ 360.

**Technologies :** C++17, Qt 6, Qt Creator, CMake et Oracle Database XE 11g.

## Contenu

- Front-end commun : fenêtre principale, navigation latérale, tableau de bord et pages modules.
- Architecture commune : `app/`, `core/database/`, `core/security/`, `modules/`.
- Connexion Oracle centralisée via `QSqlDatabase` et le pilote Qt `QOCI`.
- Schéma Oracle commun : 33 tables, 31 séquences et 31 triggers.
- Documentation des conventions de développement et des contrats d'intégration.

## 1. Prérequis

1. Oracle Database XE 11g installé et démarré.
2. Qt 6 avec un compilateur C++ compatible.
3. Qt Creator et CMake.
4. Oracle Instant Client compatible avec le pilote QOCI.
5. Pilote Qt SQL `QOCI` disponible dans les plugins SQL de la version de Qt utilisée.

Pour vérifier les pilotes disponibles :

```cpp
qDebug() << QSqlDatabase::drivers();
```

Le résultat doit contenir `QOCI`.

## 2. Création du schéma Oracle

Créer un utilisateur applicatif dédié dans Oracle XE avec un compte administrateur, si le schéma RESQ360 n'existe pas encore :

```sql
CREATE USER RESQ360 IDENTIFIED BY "ChangeMe_StrongPassword";

GRANT CREATE SESSION, CREATE TABLE, CREATE VIEW,
      CREATE SEQUENCE, CREATE PROCEDURE, CREATE TRIGGER
TO RESQ360;

ALTER USER RESQ360 QUOTA UNLIMITED ON USERS;
```

Remplacer le mot de passe d'exemple par un mot de passe fort et personnel.

Se connecter ensuite avec l'utilisateur `RESQ360` et exécuter les scripts dans cet ordre :

1. `sql/01_schema_oracle11g.sql`
2. `sql/02_seed.sql`

**Important :** ces scripts sont destinés à une première installation sur un schéma vierge. Ne pas les relancer sur une base contenant déjà les tables.

Le fichier `sql/01_schema_oracle11g_v2.sql` est une variante historique qui suppose que les 31 séquences existent déjà. Il ne constitue pas le script d'installation initiale.

Toute évolution ultérieure du schéma doit être livrée dans un nouveau fichier de migration sous `sql/migrations/`.

## 3. Ouvrir le projet dans Qt Creator

1. Cloner le dépôt GitHub.
2. Ouvrir Qt Creator.
3. Sélectionner **File > Open File or Project**.
4. Ouvrir le fichier `CMakeLists.txt`.
5. Choisir un kit Qt 6 avec un compilateur compatible.
6. Configurer les variables d'environnement de connexion Oracle.

## 4. Configuration de la connexion Oracle

La connexion est centralisée dans :

`src/core/database/DatabaseManager.cpp`

Les paramètres sont lus depuis les variables d'environnement suivantes :

| Variable | Valeur par défaut |
|---|---|
| `RESQ_DB_HOST` | `127.0.0.1` |
| `RESQ_DB_PORT` | `1521` |
| `RESQ_DB_SERVICE` | `xe` |
| `RESQ_DB_USER` | `RESQ360` |
| `RESQ_DB_PASSWORD` | À définir localement |

Exemple de configuration pour Oracle XE 11g :

```text
RESQ_DB_HOST=127.0.0.1
RESQ_DB_PORT=1521
RESQ_DB_SERVICE=xe
RESQ_DB_USER=RESQ360
RESQ_DB_PASSWORD=<votre_mot_de_passe>
```

Ne jamais enregistrer le mot de passe dans GitHub.

Si `QOCI` n'est pas disponible, vérifier l'installation du pilote Qt et la compatibilité avec Oracle Instant Client.

## 5. Organisation du travail Git

Branches recommandées :

- `main` : version stable.
- `dev` : intégration commune.
- `feature/module-1-incidents`
- `feature/module-2-fleet`
- `feature/module-3-hr`
- `feature/module-4-medical`
- `feature/module-5-missions`

Règles :

- Ne pas développer directement sur `main`.
- Chaque responsable travaille dans son dossier `src/modules/`.
- Les changements du front commun (`src/app/`, `src/core/`) passent par Pull Request vers `dev`.
- Toute modification du schéma commun doit être validée par l'équipe.
- Ne jamais commiter les mots de passe, fichiers `.env`, clés ou données personnelles réelles.
- Chaque Pull Request décrit les fichiers modifiés, les migrations SQL éventuelles et les tests effectués.

## 6. Contrats techniques communs

- Tous les identifiants techniques respectent les noms et types du schéma Oracle commun.
- Les identifiants primaires sont générés par des séquences Oracle associées à des triggers.
- Les statuts utilisent les types et contraintes définis dans le schéma.
- Les dates et heures respectent les types `DATE` ou `TIMESTAMP` définis dans les tables.
- Les références entre modules restent dans le schéma commun `RESQ360`.
- Les accès SQL passent par des classes Repository et des requêtes préparées.
- Les opérations multi-tables utilisent des transactions.
- Les actions importantes doivent être journalisées dans `AUDIT_LOG`.
- Les propositions d'affectation ne deviennent effectives qu'après validation humaine.

## 7. État du front commun

La fenêtre principale et les cinq entrées de navigation constituent le squelette commun d'intégration.

`ModulePage` est actuellement un placeholder de démonstration.

Les écrans métier détaillés, formulaires CRUD, validations et règles de calcul restent à développer par les responsables des modules.

L'authentification réelle doit être intégrée avant toute utilisation opérationnelle.