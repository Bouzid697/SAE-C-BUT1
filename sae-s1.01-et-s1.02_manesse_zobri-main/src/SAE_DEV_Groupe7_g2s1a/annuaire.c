#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "annuaire.h"
/**
 * entrée : aucune
 * pré-cond : aucune
 * sortie : aucune
 * post-cond : La fonction vide le tampon jusqu'à la fin de la ligne courante ou jusqu'à la fin du fichier.
*/
void viderTampon() {//auteur principal:Samia Mistoihi
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
/**
 * entrée annuaire, telephone: Annuaire, char
 * pré-cond : Le pointeur annuaire doit être non nul.
              telephone est un pointeur non nul.
 * sortie : Client
 * post-cond : recherche un client à l'aide de son numero de telephone.
                Retourne un pointeur vers un objet `Client` si un client avec le numéro de téléphone correspondant est trouvé.
                Retourne `NULL` si aucun client correspondant n'est trouvé.
*/
Client* rechercherClientParTelephone(Annuaire *annuaire, const char *telephone) {//auteur principal:Nicolas Manesse
    for (int i = 0; i < annuaire->nombreClients; i++) {
        if (strcmp(annuaire->clients[i].telephone, telephone) == 0) {
            return &annuaire->clients[i];
        }
    }
    return NULL;
}

/**
 * entrée annuaire : Annuaire
 * pré-cond : Le pointeur annuaire doit être non nul.
 * sortie : aucune
 * post-cond : initialise l'annuaire
*/
void initialiserAnnuaire(Annuaire *annuaire) {//auteur principal:Samia Mistoihi
    annuaire->nombreClients = 0;
}
/**
 * entrée annuaire : Annuaire
 * pré-cond : Le pointeur annuaire doit être non nul.
 * post-cond : ajoute un client dans l'annuaire si il n'est pas plein
*/
void ajouterClient(Annuaire *annuaire) {//auteur principal:Naim Zobri
    if (annuaire->nombreClients >= MAX_CLIENTS) {
        printf("L'annuaire est plein, impossible d'ajouter un nouveau client.\n");
        return;
    }

    Client *nouveauClient = &annuaire->clients[annuaire->nombreClients];
    creerClient(nouveauClient);

    annuaire->nombreClients++;
    printf("Client ajouté avec succès.\n");
}
/**
 * entrée annuaire : Annuaire
 * pré-cond : Le pointeur annuaire doit être non nul.
 * sortie : aucune
 * post-cond : modifie les informations d'un client dans l'annuaire
*/
void modifierClientAnnuaire(Annuaire *annuaire) {//auteur principal:Naim Zobri
    char telephone[15];

    printf("Entrez le numéro de téléphone du client à modifier : ");
    if (fgets(telephone, sizeof(telephone), stdin) == NULL) {
        printf("Erreur de lecture. Veuillez réessayer.\n");
        return;
    }

    telephone[strcspn(telephone, "\n")] = '\0';

    Client *client = rechercherClientParTelephone(annuaire, telephone);
    if (client == NULL) {
        printf("Aucun client trouvé avec le numéro de téléphone : %s\n", telephone);
        return;
    }

    modifierClient(client);
    printf("Client modifié avec succès.\n");
}
/**
 * entrée annuaire : Annuaire
 * pré-cond : Le pointeur annuaire doit être non nul.
 * sortie : aucune
 * post-cond : Supprime un client de l'annuaire
*/
void supprimerClient(Annuaire *annuaire) {//auteur principal:Samia Mistoihi
    char telephone[15];

    printf("Entrez le numéro de téléphone du client à supprimer : ");
    if (fgets(telephone, sizeof(telephone), stdin) == NULL) {
        printf("Erreur de lecture. Veuillez réessayer.\n");
        return;
    }

    telephone[strcspn(telephone, "\n")] = '\0';

    Client *client = rechercherClientParTelephone(annuaire, telephone);
    if (client == NULL) {
        printf("Aucun client trouvé avec le numéro de téléphone : %s\n", telephone);
        return;
    }
    int index = client - annuaire->clients;
    for (int i = index; i < annuaire->nombreClients - 1; i++) {
        annuaire->clients[i] = annuaire->clients[i + 1];
    }

    annuaire->nombreClients--;
    printf("Le client avec le numéro de téléphone '%s' a été supprimé avec succès.\n", telephone);
}
/**
 * entrée annuaire : Annuaire
 * pré-cond : Le pointeur annuaire doit être non nul.
 * sortie : aucune
 * post-cond : Parcourt tous les clients de l'annuaire :
             Si l'utilisateur a choisi d'afficher uniquement les clients avec des données manquantes, seuls les clients ayant au moins un champ vide sont affichés.
             Sinon, tous les clients sont affichés.
 */
void afficherTousClients(Annuaire *annuaire) {//auteur principal:Naim Zobri
    char choix[20];

    printf("Voulez-vous afficher uniquement les clients avec des données manquantes ? (o/n) : ");
    char confirmation;
    scanf("%c", &confirmation);
    getchar();

    while (confirmation!='n' && confirmation!='N' && confirmation!='O' && confirmation!='o')
    {
        printf("Saisie invalide entree 'o' 'O' pour oui ou 'N' 'n' pour non.\nVeuillez recommencer : ");
        scanf(" %c", &confirmation);
    }
    printf("Choisissez le critère de tri pour afficher les clients :\n");
    printf("1. Prénom (ordre alphabétique)\n");
    printf("2. Nom (ordre alphabétique)\n");
    printf("3. Ville (ordre alphabétique)\n");
    printf("4. Code Postal (ordre croissant)\n");
    printf("Entrez votre choix : ");
    fgets(choix, sizeof(choix), stdin);
    choix[strcspn(choix, "\n")] = '\0';
    if (strcmp(choix, "1") == 0) {
        qsort(annuaire->clients, annuaire->nombreClients, sizeof(Client), comparerPrenom);
    } else if (strcmp(choix, "2") == 0) {
        qsort(annuaire->clients, annuaire->nombreClients, sizeof(Client), comparerNom);
    } else if (strcmp(choix, "3") == 0) {
        qsort(annuaire->clients, annuaire->nombreClients, sizeof(Client), comparerVille);
    } else if (strcmp(choix, "4") == 0) {
        qsort(annuaire->clients, annuaire->nombreClients, sizeof(Client), comparerCodePostal);
    } else {
        printf("Choix invalide. Aucun tri effectué.\n");
        return;
    }
    if (confirmation=='n' || confirmation=='N') {
    printf("Liste des clients triée :\n");
    for (int i = 0; i < annuaire->nombreClients; i++)
        afficherClient(&annuaire->clients[i]);
    }
  else if (confirmation=='o' || confirmation=='O') {
        for (int i = 0; i < annuaire->nombreClients; i++)
          {
            Client *client = &annuaire->clients[i];
            if (strlen(client->prenom) == 0 || strlen(client->nom) == 0 || strlen(client->ville) == 0 ||
                strlen(client->codePostal) == 0 || strlen(client->telephone) == 0 || strlen(client->email) == 0 ||
                strlen(client->profession) == 0 || strlen(client->dateNaissance) == 0) {
                afficherClient(client);
            }
        }
    }
}
/**
 * entrée str1, str2 : const char, const char
 * pré-cond : str1 et str2 doivent être non null
 * sortie : int
 * post-cond : Retourne 0 si les deux chaînes sont égales en ignorant la casse.
                Retourne un entier négatif si str1 < str2 (en ignorant la casse).
                Retourne un entier positif si str1 > str2 (en ignorant la casse).
 */
int comparerTexteIgnoreCase(const char *str1, const char *str2) {//auteur principal:Naim Zobri
    while (*str1 && *str2) {
        char c1 = (*str1 >= 'A' && *str1 <= 'Z') ? *str1 + 32 : *str1;
        char c2 = (*str2 >= 'A' && *str2 <= 'Z') ? *str2 + 32 : *str2;
        if (c1 != c2) {
            return c1 - c2;
        }
        str1++;
        str2++;
    }
    return *str1 - *str2;
}
/**
 * entrée a, b: const void, const void
 * pré-cond : a et b doivent être des pointeurs valides (non null) vers la structure `Client`.
 * sortie : int
 * post-cond : Retourne 0 si les prénoms sont égaux en ignorant la casse.
                Retourne un entier négatif si le prénom de `client1` < prénom de `client2` (en ignorant la casse).
                Retourne un entier positif si le prénom de `client1` > prénom de `client2` (en ignorant la casse).
 */
int comparerPrenom(const void *a, const void *b) {//auteur principal:Naim Zobri
    Client *client1 = (Client *)a;
    Client *client2 = (Client *)b;
    return comparerTexteIgnoreCase(client1->prenom, client2->prenom);
}
/**
 * entrée a, b: const void, const void
 * pré-cond : a et b doivent être des pointeurs valides(non null)vers la structure `Client`.
 * sortie : int
 * post-cond : Retourne 0 si les prénoms sont égaux en ignorant la casse.
                Retourne un entier négatif si le nom de `client1` < nom de `client2` (en ignorant la casse).
                Retourne un entier positif si le nom de `client1` > nom de `client2` (en ignorant la casse).
 */
int comparerNom(const void *a, const void *b) {//auteur principal:Nicolas Manesse
    Client *client1 = (Client *)a;
    Client *client2 = (Client *)b;
    return comparerTexteIgnoreCase(client1->nom, client2->nom);
}
/**
 * entrée a, b: const void, const void
 * pré-cond : a et b doivent être des pointeurs valides (non null)vers dla structure `Client`.
 * sortie : int
 * post-cond : Retourne 0 si les prénoms sont égaux en ignorant la casse.
                Retourne un entier négatif si la ville de `client1` < ville de `client2` (en ignorant la casse).
                Retourne un entier positif si la ville de `client1` > ville de `client2` (en ignorant la casse).
 */
int comparerVille(const void *a, const void *b) {//auteur principal:Nicolas Manesse
    Client *client1 = (Client *)a;
    Client *client2 = (Client *)b;
    return comparerTexteIgnoreCase(client1->ville, client2->ville);
}
/**
 * entrée a, b: const void , const void
 * pré-cond : a et b doivent être des pointeurs valides (non null) vers des la structure `Client`.
 * sortie : int
 * post-cond : Retourne 0 si les prénoms sont égaux en ignorant la casse.
                Retourne un entier négatif si le code postal de `client1` < code postal de `client2` (en ignorant la casse).
                Retourne un entier positif si le code postal de `client1` > code postal de `client2` (en ignorant la casse).
 */
int comparerCodePostal(const void *a, const void *b) {//auteur principal:Nicolas Manesse
    Client *client1 = (Client *)a;
    Client *client2 = (Client *)b;
    int code1 = atoi(client1->codePostal);
    int code2 = atoi(client2->codePostal);
    return code1 - code2;
}
/**
 * entrée annuaire : Annuaire
 * pré-cond : a verifier
 * sortie : aucune
 * post-cond : Recherche un client dans l'annuaire correspondant au numéro de telephone.
            Si un client est trouvé, ses informations sont affichées dans la console.
            Si aucun client n'est trouvé, un message d'erreur est affiché.
 */
void rechercherClient(Annuaire *annuaire) {//auteur principal:Naim Zobri
    char telephone[15];

    printf("Entrez le numéro de téléphone pour rechercher un client : ");
    if (fgets(telephone, sizeof(telephone), stdin) == NULL) {
        printf("Erreur de lecture. Veuillez réessayer.\n");
        return;
    }

    telephone[strcspn(telephone, "\n")] = '\0';

    Client *client = rechercherClientParTelephone(annuaire, telephone);
    if (client == NULL) {
        printf("Aucun client trouvé avec le numéro de téléphone : %s\n", telephone);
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
}
/**
 * entrée annuaire : Annuaire
 * pré-cond : a verifier
 * sortie : aucune
 * post-cond : Parcourt tous les clients de l'annuaire et vérifie si le critère choisi correspond à la valeur saisie puis
         Affiche les informations des clients correspondant au filtre si le client est trouvé
         sinon pas d'affichage
 */
void filtrerClients(Annuaire *annuaire) {//auteur principal:Naim Zobri
    char choix[20];
    char valeur[256];

    printf("Choisissez le critère de filtrage :\n");
    printf("1. Prénom\n");
    printf("2. Nom\n");
    printf("3. Ville\n");
    printf("4. Profession\n");
    printf("Entrez votre choix : ");
    fgets(choix, sizeof(choix), stdin);
    choix[strcspn(choix, "\n")] = '\0';

    printf("Entrez la valeur du critère : ");
    fgets(valeur, sizeof(valeur), stdin);
    valeur[strcspn(valeur, "\n")] = '\0';

    printf("Résultats du filtre :\n");

    for (int i = 0; i < annuaire->nombreClients; i++) {
        int afficher = 0;

        if (strcmp(choix, "1") == 0 && strstr(annuaire->clients[i].prenom, valeur) != NULL) {
            afficher = 1;
        } else if (strcmp(choix, "2") == 0 && strstr(annuaire->clients[i].nom, valeur) != NULL) {
            afficher = 1;
        } else if (strcmp(choix, "3") == 0 && strstr(annuaire->clients[i].ville, valeur) != NULL) {
            afficher = 1;
        } else if (strcmp(choix, "4") == 0 && strstr(annuaire->clients[i].profession, valeur) != NULL) {
            afficher = 1;
        }

        if (afficher) {
            afficherClient(&annuaire->clients[i]);
        }
    }
}

