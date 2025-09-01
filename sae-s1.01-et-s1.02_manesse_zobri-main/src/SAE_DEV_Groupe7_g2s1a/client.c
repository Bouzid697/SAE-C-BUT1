#include <stdio.h>
#include <string.h>
#include "client.h"
#include "annuaire.h"

/**
 * entrée client : Client
 * pré-cond : `client` doit être un pointeur valide (non null) vers la structure `Client`.
 * sortie : aucune
 * post-cond : Crée un client a partir des informations récoltées.
*/
void creerClient(Client *client) {//auteur principal:Samia Mistoihi

    printf("Entrez le prénom : ");

    if (fgets(client->prenom, sizeof(client->prenom), stdin) != NULL) {
        client->prenom[strcspn(client->prenom, "\n")] = '\0';
    }

    printf("Entrez le nom : ");
    if (fgets(client->nom, sizeof(client->nom), stdin) != NULL) {
        client->nom[strcspn(client->nom, "\n")] = '\0';
    }

    printf("Entrez la ville en majuscule : ");
    if (fgets(client->ville, sizeof(client->ville), stdin) != NULL) {
        client->ville[strcspn(client->ville, "\n")] = '\0';
    }

    printf("Entrez le code postal : ");
    if (fgets(client->codePostal, sizeof(client->codePostal), stdin) != NULL) {
        client->codePostal[strcspn(client->codePostal, "\n")] = '\0';
    }

    printf("Entrez le téléphone sous la forme XX.XX.XX.XX.XX: ");
    if (fgets(client->telephone, sizeof(client->telephone), stdin) != NULL) {
        client->telephone[strcspn(client->telephone, "\n")] = '\0';
    }

    printf("Entrez l'adresse email : ");
    if (fgets(client->email, sizeof(client->email), stdin) != NULL) {
        client->email[strcspn(client->email, "\n")] = '\0';
    }

    printf("Entrez la profession : ");
    if (fgets(client->profession, sizeof(client->profession), stdin) != NULL) {
        client->profession[strcspn(client->profession, "\n")] = '\0';
    }

    printf("Entrez la date de naissance : ");
    if (fgets(client->dateNaissance, sizeof(client->dateNaissance), stdin) != NULL) {
        client->dateNaissance[strcspn(client->dateNaissance, "\n")] = '\0';
    }
}

/**
 * entrée client : Client
 * pré-cond : `client` doit être un pointeur valide (non null) vers la structure `Client`
 * sortie : aucune
 * post-cond : affiche les informations du client
*/
void afficherClient(Client *client) {//auteur principal:Samia Mistoihi
    printf("\n=== Informations du client ===\n");
    printf("Prénom          : %s\n", client->prenom[0] ? client->prenom : " ");
    printf("Nom             : %s\n", client->nom[0] ? client->nom : " ");
    printf("Ville           : %s\n", client->ville[0] ? client->ville : " ");
    printf("Code Postal     : %s\n", client->codePostal[0] ? client->codePostal : " ");
    printf("Téléphone       : %s\n", client->telephone[0] ? client->telephone : " ");
    printf("Adresse Email   : %s\n", client->email[0] ? client->email : " ");
    printf("Profession      : %s\n", client->profession[0] ? client->profession : " ");
    printf("Date Naissance  : %s\n", client->dateNaissance[0] ? client->dateNaissance : " ");
}
/**
 * entrée client : Client
 * pré-cond : `client` doit être un pointeur valide (non null) vers la structure `Client`.
 * sortie : aucune
 * post-cond : Modifie les informations du client.
            Si l'utilisateur laisse un champ vide lors de la modification, la valeur actuelle de ce champ est conservée.
            Une fois la modification terminée, la structure `Client` contient les nouvelles données ou conserve les données inchangées si elles ne sont pas modifiées.
*/
void modifierClient(Client *client) {//auteur principal:Samia Mistoihi



    printf("Prénom actuel : %s\n", client->prenom);
    printf("Entrez le nouveau prénom (laisser vide pour ne pas modifier) : ");
    char prenomTemp[256];
    fgets(prenomTemp, sizeof(prenomTemp), stdin);
    prenomTemp[strcspn(prenomTemp, "\n")] = '\0';
    if (strlen(prenomTemp) > 0) {
        strcpy(client->prenom, prenomTemp);
    }

    printf("Nom actuel : %s\n", client->nom);
    printf("Entrez le nouveau nom (laisser vide pour ne pas modifier) : ");
    char nomTemp[256];
    fgets(nomTemp, sizeof(nomTemp), stdin);
    nomTemp[strcspn(nomTemp, "\n")] = '\0';
    if (strlen(nomTemp) > 0) {
        strcpy(client->nom, nomTemp);
    }
    printf("Ville actuelle : %s\n", client->ville);
    printf("Entrez la nouvelle ville (laisser vide pour ne pas modifier) : ");
    char villeTemp[256];
    fgets(villeTemp, sizeof(villeTemp), stdin);
    villeTemp[strcspn(villeTemp, "\n")] = '\0';
    if (strlen(villeTemp) > 0) {
        strcpy(client->ville, villeTemp);
    }

    printf("Code postal actuel : %s\n", client->codePostal);
    printf("Entrez le nouveau code postal (laisser vide pour ne pas modifier) : ");
    char codePostalTemp[256];
    fgets(codePostalTemp, sizeof(codePostalTemp), stdin);
    codePostalTemp[strcspn(codePostalTemp, "\n")] = '\0';
    if (strlen(codePostalTemp) > 0) {
        strcpy(client->codePostal, codePostalTemp);
    }

    printf("Adresse email actuelle : %s\n", client->email);
    printf("Entrez la nouvelle adresse email (laisser vide pour ne pas modifier) : ");
    char emailTemp[256];
    fgets(emailTemp, sizeof(emailTemp), stdin);
    emailTemp[strcspn(emailTemp, "\n")] = '\0';
    if (strlen(emailTemp) > 0) {
        strcpy(client->email, emailTemp);
    }

    printf("Profession actuelle : %s\n", client->profession);
    printf("Entrez la nouvelle profession (laisser vide pour ne pas modifier) : ");
    char professionTemp[256];
    fgets(professionTemp, sizeof(professionTemp), stdin);
    professionTemp[strcspn(professionTemp, "\n")] = '\0';
    if (strlen(professionTemp) > 0) {
        strcpy(client->profession, professionTemp);
    }

    printf("Date de naissance actuelle : %s\n", client->dateNaissance);
    printf("Entrez la nouvelle date de naissance (laisser vide pour ne pas modifier) : ");
    char dateNaissanceTemp[256];
    fgets(dateNaissanceTemp, sizeof(dateNaissanceTemp), stdin);
    dateNaissanceTemp[strcspn(dateNaissanceTemp, "\n")] = '\0';
    if (strlen(dateNaissanceTemp) > 0) {
        strcpy(client->dateNaissance, dateNaissanceTemp);
    }

    printf("Les informations du client ont été mises à jour avec succès.\n");
}


