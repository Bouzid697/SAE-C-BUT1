#include <stdio.h>
#include <string.h>
#include "annuaire.h"
void viderTampon() {
    int compteurLogique = 0;
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        compteurLogique += 2;
    }
    printf("Nombre d'opérations logiques dans viderTampon : %d\n", compteurLogique);
}

Client* rechercherClientParTelephone(Annuaire *annuaire, const char *telephone) {
    int compteurLogique = 2;

    for (int i = 0; i < annuaire->nombreClients; i++) {
        compteurLogique=compteurLogique+3;
        if (strcmp(annuaire->clients[i].telephone, telephone) == 0) {
            compteurLogique++;
            printf("Nombre d'opérations logiques dans rechercherClientParTelephone : %d\n", compteurLogique);
            return &annuaire->clients[i];
        }
    }
    compteurLogique++;
    printf("Nombre d'opérations logiques dans rechercherClientParTelephone : %d\n", compteurLogique);
    return NULL;
}

void initialiserAnnuaire(Annuaire *annuaire) {
    int compteurLogique = 0;
    annuaire->nombreClients = 0;
    compteurLogique++;
    printf("Nombre d'opérations logiques dans initialiserAnnuaire : %d\n", compteurLogique);
}

void ajouterClient(Annuaire *annuaire) {
    int compteurLogique = 0;


    compteurLogique++;
    if (annuaire->nombreClients >= MAX_CLIENTS) {
        printf("L'annuaire est plein, impossible d'ajouter un nouveau client.\n");
        return;
    }


    Client *nouveauClient = &annuaire->clients[annuaire->nombreClients];
    compteurLogique++;

    creerClient(nouveauClient);
    compteurLogique++;

    annuaire->nombreClients++;
    compteurLogique++;

    printf("Client ajouté avec succès.\n");


    printf("Nombre d'opérations logiques dans ajouterClient : %d\n", compteurLogique);
}

void modifierClientAnnuaire(Annuaire *annuaire) {
    int compteurLogique = 0;
    char telephone[15];

    printf("Entrez le numéro de téléphone du client à modifier : ");
    if (fgets(telephone, sizeof(telephone), stdin) == NULL) {
        compteurLogique++;
        printf("Erreur de lecture. Veuillez réessayer.\n");
        printf("Nombre d'opérations logiques dans modifierClientAnnuaire : %d\n", compteurLogique);
        return;
    }

    compteurLogique++;
    telephone[strcspn(telephone, "\n")] = '\0';

    Client *client = rechercherClientParTelephone(annuaire, telephone);
    compteurLogique++;
    if (client == NULL) {
        printf("Aucun client trouvé avec le numéro de téléphone : %s\n", telephone);
        printf("Nombre d'opérations logiques dans modifierClientAnnuaire : %d\n", compteurLogique);
        return;
    }

    compteurLogique++;
    modifierClient(client);
    printf("Client modifié avec succès.\n");

    printf("Nombre d'opérations logiques dans modifierClientAnnuaire : %d\n", compteurLogique);
}

void supprimerClient(Annuaire *annuaire) {
    int compteurLogique = 0;
    char telephone[15];

    printf("Entrez le numéro de téléphone du client à supprimer : ");
    if (fgets(telephone, sizeof(telephone), stdin) == NULL) {
        compteurLogique++;
        printf("Erreur de lecture. Veuillez réessayer.\n");
        printf("Nombre d'opérations logiques dans supprimerClient : %d\n", compteurLogique);
        return;
    }

    compteurLogique++;
    telephone[strcspn(telephone, "\n")] = '\0';

    Client *client = rechercherClientParTelephone(annuaire, telephone);
    compteurLogique++;
    if (client == NULL) {
        printf("Aucun client trouvé avec le numéro de téléphone : %s\n", telephone);
        printf("Nombre d'opérations logiques dans supprimerClient : %d\n", compteurLogique);
        return;
    }

    int index = client - annuaire->clients;
    for (int i = index; i < annuaire->nombreClients - 1; i++) {
        compteurLogique++;
        annuaire->clients[i] = annuaire->clients[i + 1];
    }

    compteurLogique++;
    annuaire->nombreClients--;
    printf("Le client avec le numéro de téléphone '%s' a été supprimé avec succès.\n", telephone);
    printf("Nombre d'opérations logiques dans supprimerClient : %d\n", compteurLogique);
}

void afficherTousClients(Annuaire *annuaire) {
    int compteurLogique = 0;
    char choix[20];
    char afficherManquants[20];

    printf("Voulez-vous afficher uniquement les clients avec des données manquantes ? (o/n) : ");
    fgets(afficherManquants, sizeof(afficherManquants), stdin);
    compteurLogique++;
    afficherManquants[strcspn(afficherManquants, "\n")] = '\0';

    printf("Choisissez le critère de tri pour afficher les clients :\n");
    printf("1. Prénom (ordre alphabétique)\n");
    printf("2. Nom (ordre alphabétique)\n");
    printf("3. Ville (ordre alphabétique)\n");
    printf("4. Code Postal (ordre croissant)\n");
    printf("Entrez votre choix : ");
    fgets(choix, sizeof(choix), stdin);
    compteurLogique++;
    choix[strcspn(choix, "\n")] = '\0';

    if (strcmp(choix, "1") == 0) {
        compteurLogique++;
        qsort(annuaire->clients, annuaire->nombreClients, sizeof(Client), comparerPrenom);
    } else if (strcmp(choix, "2") == 0) {
        compteurLogique++;
        qsort(annuaire->clients, annuaire->nombreClients, sizeof(Client), comparerNom);
    } else if (strcmp(choix, "3") == 0) {
        compteurLogique++;
        qsort(annuaire->clients, annuaire->nombreClients, sizeof(Client), comparerVille);
    } else if (strcmp(choix, "4") == 0) {
        compteurLogique++;
        qsort(annuaire->clients, annuaire->nombreClients, sizeof(Client), comparerCodePostal);
    } else {
        compteurLogique++;
        printf("Choix invalide. Aucun tri effectué.\n");
        printf("Nombre d'opérations logiques dans afficherTousClients : %d\n", compteurLogique);
        return;
    }

    printf("Liste des clients triée :\n");
    for (int i = 0; i < annuaire->nombreClients; i++) {
        compteurLogique++;
        int afficher = 1;

        if (strcmp(afficherManquants, "o") == 0) {
            compteurLogique++;
            Client *client = &annuaire->clients[i];
            if (strlen(client->prenom) == 0 || strlen(client->nom) == 0 || strlen(client->ville) == 0 ||
                strlen(client->codePostal) == 0 || strlen(client->telephone) == 0 || strlen(client->email) == 0 ||
                strlen(client->profession) == 0 || strlen(client->dateNaissance) == 0) {
                compteurLogique++;
                afficher = 1;
            } else {
                compteurLogique++;
                afficher = 0;
            }
        }

        if (afficher) {
            compteurLogique++;
            afficherClient(&annuaire->clients[i]);
        }
    }
    printf("Nombre d'opérations logiques dans afficherTousClients : %d\n", compteurLogique);
}

void rechercherClient(Annuaire *annuaire) {
    int compteurLogique = 0;
    char telephone[15];

    printf("Entrez le numéro de téléphone pour rechercher un client : ");
    if (fgets(telephone, sizeof(telephone), stdin) == NULL) {
        compteurLogique++;
        printf("Erreur de lecture. Veuillez réessayer.\n");
        printf("Nombre d'opérations logiques dans rechercherClient : %d\n", compteurLogique);
        return;
    }

    compteurLogique++;
    telephone[strcspn(telephone, "\n")] = '\0';

    Client *client = rechercherClientParTelephone(annuaire, telephone);
    compteurLogique++;
    if (client == NULL) {
        printf("Aucun client trouvé avec le numéro de téléphone : %s\n", telephone);
        printf("Nombre d'opérations logiques dans rechercherClient : %d\n", compteurLogique);
        return;
    }

    printf("\n=== Informations du client ===\n");
    printf("Prénom          : %s\n", client->prenom[0] ? client->prenom : "Non renseigné");
    printf("Nom             : %s\n", client->nom[0] ? client->nom : "Non renseigné");
    printf("Ville           : %s\n", client->ville[0] ? client->ville : "Non renseigné");
    printf("Code Postal     : %s\n", client->codePostal[0] ? client->codePostal : "Non renseigné");
    printf("Téléphone       : %s\n", client->telephone[0] ? client->telephone : "Non renseigné");
    printf("Adresse Email   : %s\n", client->email[0] ? client->email : "Non renseigné");
    printf("Profession      : %s\n", client->profession[0] ? client->profession : "Non renseigné");
    printf("Date Naissance  : %s\n", client->dateNaissance[0] ? client->dateNaissance : "Non renseigné");
    printf("Nombre d'opérations logiques dans rechercherClient : %d\n", compteurLogique);
}

void filtrerClients(Annuaire *annuaire) {
    int compteurLogique = 0;
    char choix[20];
    char valeur[256];

    printf("Choisissez le critère de filtrage :\n");
    printf("1. Prénom\n");
    printf("2. Nom\n");
    printf("3. Ville\n");
    printf("4. Profession\n");
    printf("Entrez votre choix : ");
    fgets(choix, sizeof(choix), stdin);
    compteurLogique++;
    choix[strcspn(choix, "\n")] = '\0';

    printf("Entrez la valeur du critère : ");
    fgets(valeur, sizeof(valeur), stdin);
    compteurLogique++;
    valeur[strcspn(valeur, "\n")] = '\0';

    printf("Résultats du filtre :\n");

    for (int i = 0; i < annuaire->nombreClients; i++) {
        compteurLogique++;
        int afficher = 0;

        if (strcmp(choix, "1") == 0 && strstr(annuaire->clients[i].prenom, valeur) != NULL) {
            compteurLogique++;
            afficher = 1;
        } else if (strcmp(choix, "2") == 0 && strstr(annuaire->clients[i].nom, valeur) != NULL) {
            compteurLogique++;
            afficher = 1;
        } else if (strcmp(choix, "3") == 0 && strstr(annuaire->clients[i].ville, valeur) != NULL) {
            compteurLogique++;
            afficher = 1;
        } else if (strcmp(choix, "4") == 0 && strstr(annuaire->clients[i].profession, valeur) != NULL) {
            compteurLogique++;
            afficher = 1;
        }

        if (afficher) {
            compteurLogique++;
            afficherClient(&annuaire->clients[i]);
        }
    }
    printf("Nombre d'opérations logiques dans filtrerClients : %d\n", compteurLogique);
}

int comparerTexteIgnoreCase(const char *str1, const char *str2) {
    int compteurLogique = 0;
    while (*str1 && *str2) {
        compteurLogique++;
        char c1 = (*str1 >= 'A' && *str1 <= 'Z') ? *str1 + 32 : *str1;
        compteurLogique++;
        char c2 = (*str2 >= 'A' && *str2 <= 'Z') ? *str2 + 32 : *str2;
        compteurLogique++;
        if (c1 != c2) {
            compteurLogique++;
            printf("Nombre d'opérations logiques dans comparerTexteIgnoreCase : %d\n", compteurLogique);
            return c1 - c2;
        }
        compteurLogique++;
        str1++;
        str2++;
    }
    compteurLogique++;
    printf("Nombre d'opérations logiques dans comparerTexteIgnoreCase : %d\n", compteurLogique);
    return *str1 - *str2;
}

int comparerPrenom(const void *a, const void *b) {
    int compteurLogique = 0;
    Client *client1 = (Client *)a;
    Client *client2 = (Client *)b;
    compteurLogique++;
    int resultat = comparerTexteIgnoreCase(client1->prenom, client2->prenom);
    compteurLogique++;
    printf("Nombre d'opérations logiques dans comparerPrenom : %d\n", compteurLogique);
    return resultat;
}

int comparerNom(const void *a, const void *b) {
    int compteurLogique = 0;
    Client *client1 = (Client *)a;
    Client *client2 = (Client *)b;
    compteurLogique++;
    int resultat = comparerTexteIgnoreCase(client1->nom, client2->nom);
    compteurLogique++;
    printf("Nombre d'opérations logiques dans comparerNom : %d\n", compteurLogique);
    return resultat;
}

int comparerVille(const void *a, const void *b) {
    int compteurLogique = 0;
    Client *client1 = (Client *)a;
    Client *client2 = (Client *)b;
    compteurLogique++;
    int resultat = comparerTexteIgnoreCase(client1->ville, client2->ville);
    compteurLogique++;
    printf("Nombre d'opérations logiques dans comparerVille : %d\n", compteurLogique);
    return resultat;
}

int comparerCodePostal(const void *a, const void *b) {
    int compteurLogique = 0;
    Client *client1 = (Client *)a;
    Client *client2 = (Client *)b;
    compteurLogique++;
    int code1 = atoi(client1->codePostal);
    compteurLogique++;
    int code2 = atoi(client2->codePostal);
    compteurLogique++;
    int resultat = code1 - code2;
    compteurLogique++;
    printf("Nombre d'opérations logiques dans comparerCodePostal : %d\n", compteurLogique);
    return resultat;
}
