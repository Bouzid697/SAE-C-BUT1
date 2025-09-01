#ifndef ANNUAIRE_H
#define ANNUAIRE_H

#include "client.h"

#define MAX_CLIENTS 5001

typedef struct {
    Client clients[MAX_CLIENTS];
    int nombreClients;
} Annuaire;


void initialiserAnnuaire(Annuaire *annuaire);
void ajouterClient(Annuaire *annuaire);
void modifierClientAnnuaire(Annuaire *annuaire);
void supprimerClient(Annuaire *annuaire);
void afficherTousClients(Annuaire *annuaire);
void rechercherClient(Annuaire *annuaire);
void filtrerClients(Annuaire *annuaire);
void viderTampon();
Client* rechercherClientParTelephone(Annuaire *annuaire, const char *telephone);
int comparerCodePostal(const void *a, const void *b);
int comparerVille(const void *a, const void *b);
int comparerNom(const void *a, const void *b);
int comparerPrenom(const void *a, const void *b);
int comparerTexteIgnoreCase(const char *str1, const char *str2);
#endif
