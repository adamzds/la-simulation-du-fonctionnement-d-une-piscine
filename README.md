Ce projet porte sur la simulation du fonctionnement d'une piscine. L'objectif est de 
maîtriser les concepts fondamentaux de la gestion des processus, de l'ordonnancement et 
de la synchronisation en environnement Unix/Linux. 
Dans cette simulation, chaque baigneur est modélisé comme un processus concurrent qui 
doit accomplir une série de tâches (se déshabiller, se baigner, se rhabiller) en utilisant des 
ressources partagées limitées : les paniers ($NP$) et les cabines ($NC$). Le défi technique 
consiste à arbitrer l'accès à ces ressources pour garantir que le système reste fluide et sans 
blocage.
