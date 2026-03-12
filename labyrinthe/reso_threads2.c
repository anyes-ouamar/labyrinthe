#include <stdio.h>      
#include <stdlib.h>     
#include <pthread.h>    
#include <unistd.h>     
#include <time.h>      
#include "labyrinthe.h" 

// Definition des constantes pour le labyrinthe
#define WALL 0      
#define PATH 1      
#define ENTRANCE 2  
#define EXIT 3      
#define VISITED 4   // Case deja visitee
#define SOLUTION 5 // Case faisant partie de la solution

int MAX_THREADS = 4;         // Nombre maximum de threads autorises (modifiable par l'utilisateur)
int activeThreads = 0;       // Compteur du nombre actuel de threads actifs

// Structure pour passer plusieurs arguments a un thread
typedef struct {
    int **maze;    // Pointeur vers la matrice du labyrinthe
    int rows;      // Nombre de lignes
    int cols;      // Nombre de colonnes
    int x;         // Position actuelle x
    int y;         // Position actuelle y
    int **path;    // Matrice pour marquer le chemin trouvé
} ThreadArgs;

// Variables globales protegees par mutex
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER; // Mutex pour proteger foundExit et activeThreads
int foundExit = 0;  // Indicateur si la sortie a ete trouvee

// Directions (haut, bas, gauche, droite)
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

// Prototypes des fonctions
void *solveMazeDFS(void *args); // Fonction pour la recherche DFS multithreadee
Position findEntrance(int **maze, int rows, int cols); // Cherche l'entree
Position findExit(int **maze, int rows, int cols);     // Cherche la sortie
void markSolution(int **path, int rows, int cols, int **maze); // Marque la solution dans le labyrinthe


int main() {
    int rows, cols;
    
    // Demander a l'utilisateur le nombre de lignes et colonnes
    printf("Entrez le nombre de lignes et de colonnes : ");
    scanf("%d %d", &rows, &cols);

    // Demander le nombre maximum de threads
    printf("Entrez le nombre maximum de threads autorises : ");
    scanf("%d", &MAX_THREADS);

    srand(time(NULL)); // Initialiser la graine du generateur aleatoire

    // Allouer dynamiquement la matrice du labyrinthe
    int **maze = (int **)malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        maze[i] = (int *)malloc(cols * sizeof(int));
    }

    // Initialiser et generer aleatoirement le labyrinthe
    initializeMaze(maze, rows, cols);
    generateMaze(maze, rows, cols);

    // Afficher le labyrinthe
    printf("Labyrinthe généré :\n");
    printMaze(maze, rows, cols);

    // Trouver la position d'entree et de sortie
    Position entrance = findEntrance(maze, rows, cols);
    Position exit = findExit(maze, rows, cols);

    // Allouer dynamiquement la matrice pour stocker le chemin trouve
    int **path = (int **)malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        path[i] = (int *)malloc(cols * sizeof(int));
        for (int j = 0; j < cols; j++) {
            path[i][j] = 0; // Initialiser toutes les cases a 0 (non parcouru)
        }
    }

    // Preparer les arguments pour le premier thread
    ThreadArgs *startArgs = malloc(sizeof(ThreadArgs));
    startArgs->maze = maze;
    startArgs->rows = rows;
    startArgs->cols = cols;
    startArgs->x = entrance.x;
    startArgs->y = entrance.y;
    startArgs->path = path;

    pthread_t firstThread; // Premier thread

    // Lancer la recherche DFS dans un premier thread
    pthread_create(&firstThread, NULL, solveMazeDFS, startArgs);

    // Attendre que le premier thread finisse
    pthread_join(firstThread, NULL);

    // Si sortie trouvee, marquer la solution
    if (foundExit) {
        printf("\nLabyrinthe resolu avec succes!\n");
        markSolution(path, rows, cols, maze);
    } else {
        printf("\nPas de solution trouvee.\n");
    }

    // Afficher le labyrinthe apres la resolution
    printMaze(maze, rows, cols);

    // Liberation de la memoire allouee dynamiquement
    for (int i = 0; i < rows; i++) {
        free(maze[i]);
        free(path[i]);
    }
    free(maze);
    free(path);

    return 0;
}

// Fonction pour resoudre le labyrinthe en DFS multithreadee
void *solveMazeDFS(void *args) {
    ThreadArgs *targs = (ThreadArgs *)args; // Recuperer les arguments
    int x = targs->x; // Position actuelle x
    int y = targs->y; // Position actuelle y
    int rows = targs->rows;
    int cols = targs->cols;
    int **maze = targs->maze; // Labyrinthe
    int **path = targs->path; // Chemin actuel

    // Verifier si la sortie a deja ete trouvee
    pthread_mutex_lock(&mutex);
    if (foundExit) {
        pthread_mutex_unlock(&mutex);
        free(targs);
        return NULL; // Si oui, arreter ce thread
    }
    pthread_mutex_unlock(&mutex);

    // Verifier si la position est invalide (mur, visitee, ou hors des bornes)
    if (x < 0 || x >= rows || y < 0 || y >= cols || maze[x][y] == WALL || maze[x][y] == VISITED) {
        free(targs);
        return NULL;
    }

    // Si la case est la sortie
    if (maze[x][y] == EXIT) {
        pthread_mutex_lock(&mutex);
        foundExit = 1; // Marquer que la sortie est trouvee
        pthread_mutex_unlock(&mutex);
        path[x][y] = 1; // Marquer le chemin
        free(targs);
        return NULL;
    }

    // Marquer la case actuelle comme visitee
    pthread_mutex_lock(&mutex);
    maze[x][y] = VISITED;
    pthread_mutex_unlock(&mutex);

    path[x][y] = 1; // Marquer cette case dans le chemin

    pthread_t threads[4];      // Tableau pour stocker les threads
    int threadCreated[4] = {0}; // Indique si un thread a ete cree pour une direction

    // Explorer dans les 4 directions
    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i]; // Nouvelle position x
        int ny = y + dy[i]; // Nouvelle position y

        pthread_mutex_lock(&mutex);
        int canCreateThread = (activeThreads < MAX_THREADS && !foundExit);
        if (canCreateThread) {
            activeThreads++; // Incrementer le nombre de threads actifs
        }
        pthread_mutex_unlock(&mutex);

        // Preparer les arguments pour la nouvelle direction
        ThreadArgs *newArgs = malloc(sizeof(ThreadArgs));
        newArgs->maze = maze;
        newArgs->rows = rows;
        newArgs->cols = cols;
        newArgs->x = nx;
        newArgs->y = ny;
        newArgs->path = path;

        if (canCreateThread) {
            pthread_create(&threads[i], NULL, solveMazeDFS, newArgs);
            threadCreated[i] = 1; // Un thread a ete cree pour cette direction
        } else {
            solveMazeDFS(newArgs); // Appeler recursivement dans le meme thread
        }
    }

    // Attendre la fin des threads crees
    for (int i = 0; i < 4; i++) {
        if (threadCreated[i]) {
            pthread_join(threads[i], NULL);
            pthread_mutex_lock(&mutex);
            activeThreads--; // Decrementer le nombre de threads actifs
            pthread_mutex_unlock(&mutex);
        }
    }

    // Si la sortie n'est pas trouvee depuis cette branche, annuler le marquage
    if (!foundExit) {
        path[x][y] = 0;
    }

    free(targs); // Liberer la memoire
    return NULL;
}



// Chercher la sortie du labyrinthe
Position findExit(int **maze, int rows, int cols) {
    Position exit;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (maze[i][j] == EXIT) {
                exit.x = i;
                exit.y = j;
                return exit;
            }
        }
    }
    exit.x = exit.y = 0; // Valeur par defaut si non trouve
    return exit;
}

// Marquer le chemin de la solution dans le labyrinthe
void markSolution(int **path, int rows, int cols, int **maze) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (path[i][j] == 1) {
                maze[i][j] = SOLUTION; // Marquer la case comme etant dans la solution
            }
        }
    }
}


