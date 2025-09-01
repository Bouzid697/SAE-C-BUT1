#include <stdio.h>
#include <string.h>
#include "fichier.h"
#include "client.h"

int chargerClient(Client *client, const char *ligne) {
    int compteurLogique = 0;
    memset(client, 0, sizeof(Client));
    compteurLogique++;

    char *champs[] = {
        client->prenom,
        client->nom,
        client->ville,
        client->telephone,
        client->email,
        client->profession,
        client->dateNaissance
    };
    compteurLogique++;

    int champIndex = 0;
    int charIndex = 0;
    int ligneLength = strlen(ligne);
    compteurLogique++;

    for (int i = 0; i <= ligneLength; i++) {
        compteurLogique++;
        if (ligne[i] == ',' || ligne[i] == '\0') {
            compteurLogique++;
            champs[champIndex][charIndex] = '\0';
            champIndex++;
            charIndex = 0;
            compteurLogique++;
            if (champIndex >= 7) break;
        } else {
            compteurLogique++;
            if (charIndex < 255) {
                compteurLogique++;
                champs[champIndex][charIndex] = ligne[i];
                charIndex++;
            }
        }
    }

    for (int i = champIndex; i < 7; i++) {
        compteurLogique++;
        strcpy(champs[i], "");
    }

    if (client->ville[0] != '\0') {
        compteurLogique++;
        char *lastSpace = strrchr(client->ville, ' ');
        if (lastSpace != NULL) {
            compteurLogique++;
            strncpy(client->codePostal, lastSpace + 1, sizeof(client->codePostal) - 1);
            client->codePostal[sizeof(client->codePostal) - 1] = '\0';
            *lastSpace = '\0';
        } else {
            compteurLogique++;
            strcpy(client->codePostal, "");
        }
    } else {
        compteurLogique++;
        strcpy(client->codePostal, "");
    }

    printf("Nombre d'opérations logiques dans chargerClient : %d\n", compteurLogique);
    return 1;
}

void chargerAnnuaire(const char *nomFichier, Annuaire *annuaire) {
    int compteurLogique = 0;
    FILE *fichier = fopen(nomFichier, "r");
    compteurLogique++;
    if (fichier == NULL) {
        compteurLogique++;
        printf("Erreur : impossible d'ouvrir le fichier %s.\n", nomFichier);
        printf("Nombre d'opérations logiques dans chargerAnnuaire : %d\n", compteurLogique);
        return;
    }

    char ligne[256];
    annuaire->nombreClients = 0;
    compteurLogique++;

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        compteurLogique++;
        ligne[strcspn(ligne, "\n")] = '\0';
        compteurLogique++;

        int champs = 0;
        for (char *c = ligne; *c != '\0'; c++) {
            compteurLogique++;
            if (*c == ',') champs++;
        }

        compteurLogique++;
        if (champs < 6) {
            compteurLogique++;
            printf("Ligne mal formatée ignorée : %s\n", ligne);
            continue;
        }

        compteurLogique++;
        if (chargerClient(&annuaire->clients[annuaire->nombreClients], ligne)) {
            compteurLogique++;
            annuaire->nombreClients++;
        }
    }

    fclose(fichier);
    compteurLogique++;
    printf("Nombre d'opérations logiques dans chargerAnnuaire : %d\n", compteurLogique);
}

int sauvegarderAnnuaire(const char *nomFichier, Annuaire *annuaire) {
    int compteurLogique = 0;
    printf("Tentative d'ouverture du fichier : %s\n", nomFichier);

    FILE *fichier = fopen(nomFichier, "w");
    compteurLogique++;
    if (fichier == NULL) {
        compteurLogique++;
        perror("Erreur");
        printf("Nombre d'opérations logiques dans sauvegarderAnnuaire : %d\n", compteurLogique);
        return 0;
    }

    for (int i = 0; i < annuaire->nombreClients; i++) {
        compteurLogique++;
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
    compteurLogique++;
    printf("Nombre d'opérations logiques dans sauvegarderAnnuaire : %d\n", compteurLogique);
    return 1;
}



