#pragma execution_character_set("utf-8")

#include <stdio.h>
#include "boiteaoutils.h"
// structure utilisateur


int main(void) {
    int choix = display_main_menu();
    while (choix != 9) {
        if (choix == 1) {
            ajouter_utilisateurs();
        } else if (choix == 2) {
            afficher_utilisateurs();
        }
        choix = display_main_menu();
    }

    printf("Fermeture du programme.\n");
    return 0;
}
