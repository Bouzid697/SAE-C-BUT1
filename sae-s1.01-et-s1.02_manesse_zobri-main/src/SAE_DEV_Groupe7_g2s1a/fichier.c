#include <stdio.h>
#include <string.h>
#include "fichier.h"
#include "client.h"

/**
 * entrée client, ligne : Client, const char
 * pré-cond :  `client` est un pointeur valide(non null) vers la structure `Client`.
 * sortie : int
 * post-cond :  Charge les informations du client ^puis retourne 1 en cas de succes
*/
int chargerClient(Client *client, const char *ligne) {//auteur principal:Nicolas Manesse
    memset(client, 0, sizeof(Client));
    char *champs[] = {
        client->prenom,
        client->nom,
        client->ville,
        client->telephone,
        client->email,
        client->profession,
        client->dateNaissance
    };
    int champIndex = 0;
    int charIndex = 0;
    int ligneLength = strlen(ligne);

    for (int i = 0; i <= ligneLength; i++) {
        if (ligne[i] == ',' || ligne[i] == '\0') {
            champs[champIndex][charIndex] = '\0';
            champIndex++;
            charIndex = 0;
            if (champIndex >= 7) break;
        } else {
            if (charIndex < 255) {
                champs[champIndex][charIndex] = ligne[i];
                charIndex++;
            }
        }
    }
    for (int i = champIndex; i < 7; i++) {
        strcpy(champs[i], "");
    }
    if (client->ville[0] != '\0') {
        char *lastSpace = strrchr(client->ville, ' ');
        if (lastSpace != NULL) {
            strncpy(client->codePostal, lastSpace + 1, sizeof(client->codePostal) - 1);
            client->codePostal[sizeof(client->codePostal) - 1] = '\0';
            *lastSpace = '\0';
        } else {
            strcpy(client->codePostal, "");
        }
    } else {
        strcpy(client->codePostal, "");
    }

    return 1;
}
/**
 * entrée nomFichier, annuaire : const char, Annuaire
 * pré-cond : `annuaire` est un pointeur valide(non null) vers la structure `Annuaire`.
 * sortie : aucune
 * post-cond : L'annuaire est rempli avec les clients valides extraits du fichier.
            Les lignes mal formatées sont ignorées.
            Le nombre de clients est mis à jour.
*/
void chargerAnnuaire(const char *nomFichier, Annuaire *annuaire) {//auteur principal:Nicolas Manesse
    FILE *fichier = fopen(nomFichier, "r");
    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier %s.\n", nomFichier);
        return;
    }

    char ligne[256];
    annuaire->nombreClients = 0;

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
    ligne[strcspn(ligne, "\n")] = '\0';


    int champs = 0;
    for (char *c = ligne; *c != '\0'; c++) {
        if (*c == ',') champs++;
    }

    if (champs < 6) { // Il faut au moins 6 délimiteurs pour avoir 7 champs
        printf("Ligne mal formatée ignorée : %s\n", ligne);
        continue;
    }

    if (chargerClient(&annuaire->clients[annuaire->nombreClients], ligne)) {
        annuaire->nombreClients++;
    }
}

    fclose(fichier);
}
/**
 * entrée client : Client
 * pré-cond : `annuaire` est un pointeur valide (non null) vers la structure `Annuaire`.
 * sortie : int
 * post-cond :  Écrit les données de l'annuaire dans le fichier sous forme CSV.
            Chaque client est enregistré sur une ligne, avec les champs séparés par des virgules.
            Retourne 1 en cas de succès, 0 si erreur.
*/
int sauvegarderAnnuaire(const char *nomFichier, Annuaire *annuaire) {//auteur principal:Nicolas Manesse

    printf("Tentative d'ouverture du fichier : %s\n", nomFichier);

    FILE *fichier = fopen(nomFichier, "w");
    if (fichier == NULL) {
        perror("Erreur");
        return 0;
    }
    for (int i = 0; i < annuaire->nombreClients; i++) {
        Client *client = &annuaire->clients[i];
        fprintf(fichier, "%s,%s,%s %s,%s,%s,%s,%s\n",
                client->prenom[0] ? client->prenom : "",
                client->nom[0] ? client->nom : "",
                client->ville[0] ? client->ville : "",
                client->codePostal[0] ? client->codePostal : "",
                client->telephone[0] ? client->telephone : "",
                client->email[0] ? client->email : "",
                client->profession[0] ? client->profession : "",
                client->dateNaissance[0] ? client->dateNaissance : "");
    }

    fclose(fichier);
    return 1;
}



