#include <stdio.h>
#include "client.h"
#include "annuaire.h"
#include "fichier.h"
#include <locale.h>//pour les accent #smart
void afficherMenu();

int main() {
    setlocale(LC_ALL, "");//pour les accent #smart v2
    Annuaire annuaire;
    initialiserAnnuaire(&annuaire);

    const char *cheminFichier = "data/annuaire_exemple.csv";
    chargerAnnuaire(cheminFichier, &annuaire);



    int choix;
     do {
        afficherMenu();
        printf("Choix : ");

        scanf("%d", &choix);
        viderTampon();

        switch (choix) {
            case 1:
                ajouterClient(&annuaire);
                break;

            case 2:
                modifierClientAnnuaire(&annuaire);
                printf("Voulez-vous sauvegarder les modifications ? (o/n) : ");
                char reponse;
                scanf(" %c", &reponse);
                viderTampon();
                if (reponse == 'o' || reponse == 'O') {
                    sauvegarderAnnuaire(cheminFichier,&annuaire);
                }
                break;

            case 3:
                supprimerClient(&annuaire);
                break;
            case 4:
                afficherTousClients(&annuaire);
                break;
             case 5:
                rechercherClient(&annuaire);
                break;
            case 6:
                filtrerClients(&annuaire);
                break;
            case 7:
                sauvegarderAnnuaire(cheminFichier,&annuaire);
                break;
            case 0:
                printf("Au revoir !\n");
                break;
            default:
                printf("Option invalide. Veuillez réessayer.\n");
        }
    } while (choix != 0);

    return 0;
}
/**
 * entrée : aucune
 * pré-cond : aucune
 * sortie : aucune
 * post-cond : Affiche le menu
*/
void afficherMenu() {
    printf("\n===== MENU =====\n");
    printf("1. Ajouter un client\n");
    printf("2. Modifier un client\n");
    printf("3. Supprimer un client\n");
    printf("4. Afficher tous les clients\n");
    printf("5. Rechercher un client\n");
    printf("6. Filtrer les clients\n");
    printf("7. Sauvegarder l'annuaire\n");
    printf("0. Quitter\n");
}
