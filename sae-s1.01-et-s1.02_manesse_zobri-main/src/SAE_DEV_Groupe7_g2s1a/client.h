#ifndef CLIENT_H
#define CLIENT_H

typedef struct {
    char prenom[50];
    char nom[50];
    char ville[50];
    char codePostal[15];
    char telephone[15];
    char email[100];
    char profession[50];
    char dateNaissance[15];
} Client;

// Prototypes des fonctions pour gérer les clients
void creerClient(Client *client);//auteur principal:Samia Mistoihi
void afficherClient(Client *client);//auteur principal:Samia Mistoihi
void modifierClient(Client *client);//auteur principal:Samia Mistoihi


#endif
