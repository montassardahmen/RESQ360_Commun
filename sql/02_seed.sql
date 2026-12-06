-- Données de référence minimales. À exécuter après 01_schema.sql.
INSERT INTO ROLE(role_name, description) VALUES ('ADMIN', 'Administration de la plateforme');
INSERT INTO ROLE(role_name, description) VALUES ('OPERATOR', 'Coordination des urgences');
INSERT INTO ROLE(role_name, description) VALUES ('RESOURCE_MANAGER', 'Gestion des ressources');
INSERT INTO ROLE(role_name, description) VALUES ('SUPERVISOR', 'Consultation et supervision');

INSERT INTO INCIDENT_CATEGORY(category_name, description, default_priority) VALUES ('MEDICAL', 'Urgence médicale', 1);
INSERT INTO INCIDENT_CATEGORY(category_name, description, default_priority) VALUES ('FIRE', 'Incendie', 2);
INSERT INTO INCIDENT_CATEGORY(category_name, description, default_priority) VALUES ('ACCIDENT', 'Accident', 2);
INSERT INTO INCIDENT_CATEGORY(category_name, description, default_priority) VALUES ('FLOOD', 'Inondation', 2);

INSERT INTO SPECIALTY(specialty_name, description) VALUES ('URGENCES', 'Service des urgences');
INSERT INTO SPECIALTY(specialty_name, description) VALUES ('CARDIOLOGIE', 'Prise en charge cardiovasculaire');
INSERT INTO SPECIALTY(specialty_name, description) VALUES ('TRAUMATOLOGIE', 'Prise en charge des traumatismes');

COMMIT;
