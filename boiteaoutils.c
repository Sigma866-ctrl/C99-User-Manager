//
// Created by Le A on 07-08-25.
//
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdio.h>
#include "boiteaoutils.h"

typedef struct {
    char* nom;
    int age;
    char* matricule;
    char* numero;
} User;

// fonctions de validation
bool isOnlyAlphabets(const char *str) {
    if (str == NULL) return false;
    for (int i = 0; i < strlen(str); i++) {
        if (!isalpha((unsigned char)str[i])) return false;
    }
    return true;
}

bool isOnlyDigits(const char *str) {
    if (str == NULL) return false;
    for (int i = 0; i < strlen(str); i++) {
        if (!isdigit((unsigned char)str[i])) return false;
    }
    return true;
}

bool isAlphaNum(const char *str) {
    if (str == NULL) return false;
    for (int i = 0; i < strlen(str); i++) {
        if (!isalnum((unsigned char)str[i])) return false;
    }
    return true;
}

// menu principal
int display_main_menu(void) {
    int choix;
    int is_int;

    do {
        system("cls"); // sous Linux/Mac: system("clear");
        printf("================================== MENU ==================================\n");
        printf("1) Ajouter un utilisateur\n");
        printf("2) Afficher les utilisateurs\n");
        printf("\n");
        printf("9) Quitter\n");
        printf("Votre choix : ");
        is_int = scanf("%d", &choix);
        while (getchar() != '\n'); // vider le buffer

        if (is_int != 1) {
            printf("MAUVAIS TYPE. Entrez un nombre.\n");
        } else if (choix != 1 && choix != 2 && choix != 9) {
            printf("VALEUR HORS DE PORTEE. Choisissez 1, 2 ou 9.\n");
            is_int = 0;
        }
    } while (is_int != 1);

    return choix;
}

// fonction d'ajout
void ajouter_utilisateurs() {
    User Utilisateur;
    char nom[16];
    int age;
    char matricule[8];
    char numero[11];
    FILE *registre;

    // Nom
    do {
        printf("Nom de l'utilisateur : ");
        scanf("%15s", nom);
        while (getchar() != '\n'); // flush
        if (!isOnlyAlphabets(nom)) {
            printf("Nom invalide. Entrez uniquement des lettres.\n");
        }
    } while (!isOnlyAlphabets(nom));
    Utilisateur.nom = strdup(nom);

    // Âge
    do {
        printf("Age de %s : ", Utilisateur.nom);
        int result = scanf("%d", &age);
        while (getchar() != '\n');
        if (result != 1) {
            printf("MAUVAIS TYPE. Entrez un nombre entier.\n");
            age = -1;
        } else if (age <= 0 || age > 125) {
            printf("VALEUR IMPROBABLE. Âge entre 1 et 125.\n");
            age = -1;
        }
    } while (age < 0);
    Utilisateur.age = age;

    // Matricule
    do {
        printf("Matricule (alphanumerique) : ");
        scanf("%7s", matricule);
        while (getchar() != '\n');
        if (!isAlphaNum(matricule)) {
            printf("Matricule invalide. Alphanumeriques seulement.\n");
        }
    } while (!isAlphaNum(matricule));
    Utilisateur.matricule = strdup(matricule);

    // Numéro
    do {
        printf("Numero de telephone (10 chiffres) : ");
        scanf("%10s", numero);
        while (getchar() != '\n');
        if (!isOnlyDigits(numero) || strlen(numero) != 10) {
            printf("Numero invalide. Doit contenir exactement 10 chiffres.\n");
        }
    } while (!isOnlyDigits(numero) || strlen(numero) != 10);
    Utilisateur.numero = strdup(numero);

    // Sauvegarde dans le fichier
    registre = fopen("registre.txt", "a+");
    if (registre == NULL) {
        printf("Erreur a l'ouverture du fichier.\n");
        exit(1);
    }

    fprintf(registre, "{\n \"Nom\" :%s\n \"Age\" : %d\n \"Mat\" : %s\n \"Num\" : %s\n}\n",
            Utilisateur.nom,
            Utilisateur.age,
            Utilisateur.matricule,
            Utilisateur.numero);

    fclose(registre);

    printf("Utilisateur ajoute avec succes.\n");
    system("pause");
}

void afficher_utilisateurs() {
    FILE *donnees = fopen("registre.txt", "r");
    if (donnees == NULL) {
        printf("Échec de l'ouverture du fichier.\n");
        exit(1);
    }

    char buffer[256];
    printf("\n==================== UTILISATEURS ENREGISTRES ====================\n\n");

    int ligne = 0;
    while (fgets(buffer, sizeof(buffer), donnees) != NULL) {
        printf("%s", buffer);
        // Si la ligne contient juste un }, on ajoute un espace après un utilisateur
        if (strchr(buffer, '}')) {
            printf("\n");
        }
        ligne++;
    }

    printf("\n===================================================================\n\n");

    fclose(donnees);
    system("pause");
}