# Projet : Résolution de Labyrinthe avec Threads

# Membres du groupe :
-CHAOUCHE Yanis
-OUAMAR Anyes 


## Description Générale

Ce projet génère un labyrinthe simple (avec une entrée et une sortie) et propose plusieurs méthodes de résolution :

- Résolution simple sans threads
- Résolution multithreads sans limitation
- Résolution multithreads avec limitation du nombre de threads 

---

## Structure du Projet

| Fichier | Rôle |
|:---|:---|
| `labyrinthe.c` | Génère dynamiquement un labyrinthe et fournit les fonctions d'affichage. |
| `labyrinthe.h` | Contient les déclarations de types et de fonctions pour le labyrinthe. |
| `reso_simple.c` | Résout le labyrinthe de manière récursive simple (sans threads). |
| `reso_threads.c` | Résout le labyrinthe en créant un thread pour chaque mouvement sans limiter le nombre de threads. |
| `reso_threads2.c` | Résout le labyrinthe en limitant le nombre de threads actifs et en utilisant DFS. |
| `README.txt` | Ce fichier d'explication. |

---

## Compilation

Dans un terminal, j'ai utilisé les commandes suivantes selon la version que j'aimerais tester :

***Résolution simple : 
       *Compilation: 
        -gcc reso_simple.c labyrinthe.c -o labyrinthe
       *Exécution : 
        -./labyrinthe


***Résolution par des threads sans limiter le nombre de ces derniers : 
       *Compilation : 
        -gcc reso_threads.c labyrinthe.c -o labyrinthe_threads -lpthread
       *Exécution : 
        -./labyrinthe_threads

***Résolution en limitant le nombre de threads : 
       *Compilation : 
        -gcc reso_threads2.c labyrinthe.c -o labyrinthe_threads2 -lpthread
       *Exécution : 
        -./labyrinthe_threads2


