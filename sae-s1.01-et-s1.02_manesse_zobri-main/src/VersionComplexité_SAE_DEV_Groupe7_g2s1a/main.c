#include <stdio.h>
#include "client.h"
#include "annuaire.h"
#include "fichier.h"
#include <locale.h>//pour les accent #smart
void afficherMenu();

int main() {
    setlocale(LC_ALL, ""); // Pour les accents
    Annuaire annuaire;
    initialiserAnnuaire(&annuaire);

    const char *cheminFichier = "data/annuaire_exemple.csv";
    chargerAnnuaire(cheminFichier, &annuaire);

    int choix;
    int compteurTotal = 0; // Compteur total des opérations logiques

    do {
        afficherMenu();
        printf("Choix : ");

        scanf("%d", &choix);
        viderTampon();
        compteurTotal += 2;

        switch (choix) {
            case 1:
                ajouterClient(&annuaire);
                compteurTotal += 1;
                break;

            case 2:
                modifierClientAnnuaire(&annuaire);
                compteurTotal += 1;
                printf("Voulez-vous sauvegarder les modifications ? (o/n) : ");
                char reponse;
                scanf(" %c", &reponse);
                viderTampon();
                compteurTotal += 2;

                if (reponse == 'o' || reponse == 'O') {
                    sauvegarderAnnuaire(cheminFichier, &annuaire);
                    compteurTotal += 1;
                }
                break;

            case 3:
                supprimerClient(&annuaire);
                compteurTotal += 1;
                break;

            case 4:
                afficherTousClients(&annuaire);
                compteurTotal += 1;
                break;

            case 5:
                rechercherClient(&annuaire);
                compteurTotal += 1;
                break;

            case 6:
                filtrerClients(&annuaire);
                compteurTotal += 1;
                break;

            case 7:
                sauvegarderAnnuaire(cheminFichier, &annuaire);
                compteurTotal += 1;
                break;

            case 0:
                printf("Au revoir !\n");
                compteurTotal += 1;
                break;

            default:
                printf("Option invalide. Veuillez réessayer.\n");
                compteurTotal += 1;
        }
    } while (choix != 0);

    printf("Nombre total d'opérations logiques dans le programme : %d\n", compteurTotal);
    return 0;
}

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

