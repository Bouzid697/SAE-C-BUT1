#include <stdio.h>
#include <string.h>
#include "client.h"
#include "annuaire.h"
void creerClient(Client *client) {
    int compteurLogique = 0;

    printf("Entrez le prénom : ");
    if (fgets(client->prenom, sizeof(client->prenom), stdin) != NULL) {
        compteurLogique++;
        client->prenom[strcspn(client->prenom, "\n")] = '\0';
    }

    printf("Entrez le nom : ");
    if (fgets(client->nom, sizeof(client->nom), stdin) != NULL) {
        compteurLogique++;
        client->nom[strcspn(client->nom, "\n")] = '\0';
    }

    printf("Entrez la ville en majuscule : ");
    if (fgets(client->ville, sizeof(client->ville), stdin) != NULL) {
        compteurLogique++;
        client->ville[strcspn(client->ville, "\n")] = '\0';
    }

    printf("Entrez le code postal : ");
    if (fgets(client->codePostal, sizeof(client->codePostal), stdin) != NULL) {
        compteurLogique++;
        client->codePostal[strcspn(client->codePostal, "\n")] = '\0';
    }

    printf("Entrez le téléphone sous la forme XX.XX.XX.XX.XX: ");
    if (fgets(client->telephone, sizeof(client->telephone), stdin) != NULL) {
        compteurLogique++;
        client->telephone[strcspn(client->telephone, "\n")] = '\0';
    }

    printf("Entrez l'adresse email : ");
    if (fgets(client->email, sizeof(client->email), stdin) != NULL) {
        compteurLogique++;
        client->email[strcspn(client->email, "\n")] = '\0';
    }

    printf("Entrez la profession : ");
    if (fgets(client->profession, sizeof(client->profession), stdin) != NULL) {
        compteurLogique++;
        client->profession[strcspn(client->profession, "\n")] = '\0';
    }

    printf("Entrez la date de naissance : ");
    if (fgets(client->dateNaissance, sizeof(client->dateNaissance), stdin) != NULL) {
        compteurLogique++;
        client->dateNaissance[strcspn(client->dateNaissance, "\n")] = '\0';
    }

    printf("Nombre d'opérations logiques dans creerClient : %d\n", compteurLogique);
}

void afficherClient(Client *client) {
    int compteurLogique = 0;

    printf("\n=== Informations du client ===\n");
    printf("Prénom          : %s\n", client->prenom[0] ? client->prenom : " ");
    compteurLogique++;
    printf("Nom             : %s\n", client->nom[0] ? client->nom : " ");
    compteurLogique++;
    printf("Ville           : %s\n", client->ville[0] ? client->ville : " ");
    compteurLogique++;
    printf("Code Postal     : %s\n", client->codePostal[0] ? client->codePostal : " ");
    compteurLogique++;
    printf("Téléphone       : %s\n", client->telephone[0] ? client->telephone : " ");
    compteurLogique++;
    printf("Adresse Email   : %s\n", client->email[0] ? client->email : " ");
    compteurLogique++;
    printf("Profession      : %s\n", client->profession[0] ? client->profession : " ");
    compteurLogique++;
    printf("Date Naissance  : %s\n", client->dateNaissance[0] ? client->dateNaissance : " ");
    compteurLogique++;

    printf("Nombre d'opérations logiques dans afficherClient : %d\n", compteurLogique);
}

void modifierClient(Client *client) {
    int compteurLogique = 0;

    printf("Prénom actuel : %s\n", client->prenom);
    printf("Entrez le nouveau prénom (laisser vide pour ne pas modifier) : ");
    char prenomTemp[256];
    fgets(prenomTemp, sizeof(prenomTemp), stdin);
    prenomTemp[strcspn(prenomTemp, "\n")] = '\0';
    if (strlen(prenomTemp) > 0) {
        compteurLogique++;
        strcpy(client->prenom, prenomTemp);
    }

    printf("Nom actuel : %s\n", client->nom);
    printf("Entrez le nouveau nom (laisser vide pour ne pas modifier) : ");
    char nomTemp[256];
    fgets(nomTemp, sizeof(nomTemp), stdin);
    nomTemp[strcspn(nomTemp, "\n")] = '\0';
    if (strlen(nomTemp) > 0) {
        compteurLogique++;
        strcpy(client->nom, nomTemp);
    }

    printf("Ville actuelle : %s\n", client->ville);
    printf("Entrez la nouvelle ville (laisser vide pour ne pas modifier) : ");
    char villeTemp[256];
    fgets(villeTemp, sizeof(villeTemp), stdin);
    villeTemp[strcspn(villeTemp, "\n")] = '\0';
    if (strlen(villeTemp) > 0) {
        compteurLogique++;
        strcpy(client->ville, villeTemp);
    }

    printf("Code postal actuel : %s\n", client->codePostal);
    printf("Entrez le nouveau code postal (laisser vide pour ne pas modifier) : ");
    char codePostalTemp[256];
    fgets(codePostalTemp, sizeof(codePostalTemp), stdin);
    codePostalTemp[strcspn(codePostalTemp, "\n")] = '\0';
    if (strlen(codePostalTemp) > 0) {
        compteurLogique++;
        strcpy(client->codePostal, codePostalTemp);
    }

    printf("Adresse email actuelle : %s\n", client->email);
    printf("Entrez la nouvelle adresse email (laisser vide pour ne pas modifier) : ");
    char emailTemp[256];
    fgets(emailTemp, sizeof(emailTemp), stdin);
    emailTemp[strcspn(emailTemp, "\n")] = '\0';
    if (strlen(emailTemp) > 0) {
        compteurLogique++;
        strcpy(client->email, emailTemp);
    }

    printf("Profession actuelle : %s\n", client->profession);
    printf("Entrez la nouvelle profession (laisser vide pour ne pas modifier) : ");
    char professionTemp[256];
    fgets(professionTemp, sizeof(professionTemp), stdin);
    professionTemp[strcspn(professionTemp, "\n")] = '\0';
    if (strlen(professionTemp) > 0) {
        compteurLogique++;
        strcpy(client->profession, professionTemp);
    }

    printf("Date de naissance actuelle : %s\n", client->dateNaissance);
    printf("Entrez la nouvelle date de naissance (laisser vide pour ne pas modifier) : ");
    char dateNaissanceTemp[256];
    fgets(dateNaissanceTemp, sizeof(dateNaissanceTemp), stdin);
    dateNaissanceTemp[strcspn(dateNaissanceTemp, "\n")] = '\0';
    if (strlen(dateNaissanceTemp) > 0) {
        compteurLogique++;
        strcpy(client->dateNaissance, dateNaissanceTemp);
    }

    printf("Les informations du client ont été mises à jour avec succès.\n");
    printf("Nombre d'opérations logiques dans modifierClient : %d\n", compteurLogique);
}


