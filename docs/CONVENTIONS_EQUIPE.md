# Conventions d'équipe et contrats d'intégration

## Responsabilités fonctionnelles
- Zaid Nasri — Module 1 : recherche avancée, incidents et risques.
- Mohamed Jarraya — Module 2 : QR Code, flotte, équipements et logistique.
- Mariem Ben Taleb Mohamed — Module 3 : historique du personnel, équipes et compétences.
- Rayen Abassi — Module 4 : filtres des établissements, hôpitaux et abris.
- Montassar Dahmen — Module 5 : statistiques des missions, planification et optimisation.

## Règles d'architecture
- `MainWindow` et la navigation sont communes : ne pas créer une deuxième fenêtre principale par module.
- Chaque module fournit un QWidget racine à intégrer dans `QStackedWidget`.
- Les accès SQL passent par des classes Repository (QSqlQuery préparées), jamais directement dans les boutons.
- La logique métier passe par des Services.
- Les formulaires réutilisent les mêmes conventions de validation et de messages.
- Ne pas modifier le schéma partagé sans Pull Request et validation de l'équipe.

## Dossiers à créer par les responsables
- `src/modules/module1_incidents/`
- `src/modules/module2_fleet/`
- `src/modules/module3_hr/`
- `src/modules/module4_medical/`
- `src/modules/module5_missions/`

Chaque dossier devrait contenir au minimum : `*Page.h/.cpp`, `*Service.h/.cpp`, `*Repository.h/.cpp`.

## Règles SQL
- Préfixer les contraintes/index spécifiques si nécessaire (`ck_`, `fk_`, `uq_`, `idx_`).
- Toute évolution SQL doit être livrée dans un nouveau fichier `sql/migrations/Vxxx_description.sql`.
- Ne jamais modifier silencieusement `01_schema.sql` après que l'équipe l'a exécuté : créer une migration.
- Utiliser des requêtes préparées et des transactions pour les opérations multi-tables.
- Les dates sont en `DATE` ou `TIMESTAMP` selon le besoin ; respecter le type défini dans le schéma.
- Les suppressions de données opérationnelles doivent être évaluées : préférer l'archivage quand l'historique doit être conservé.

## Important
Le schéma est un socle initial basé sur le cahier des charges. Avant la première exécution collective, relire ensemble les noms de colonnes, contraintes et statuts, puis figer la version `V1`.
