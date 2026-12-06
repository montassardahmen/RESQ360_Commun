# Contrat du front commun

La fenêtre `MainWindow` appartient à l'équipe entière et contient :
- la navigation persistante ;
- le tableau de bord ;
- l'indicateur de connexion Oracle ;
- un espace central `QStackedWidget`.

Chaque responsable développe sa page comme un `QWidget` autonome. La page doit être enregistrée dans la navigation commune et ne doit pas créer une seconde application ni un second `QMainWindow`.

Pour l'instant, `ModulePage` est un placeholder de démonstration. À l'intégration, remplacer chaque placeholder par la page réelle du module correspondant.
