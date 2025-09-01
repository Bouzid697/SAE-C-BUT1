#ifndef ANNUAIRE_H
#define ANNUAIRE_H

#include "client.h"

#define MAX_CLIENTS 5001

typedef struct {
    Client clients[MAX_CLIENTS];
    int nombreClients;
} Annuaire;


void initialiserAnnuaire(Annuaire *annuaire);//auteur principal:Samia Mistoihi
void ajouterClient(Annuaire *annuaire);//auteur principal:Naim Zobri
void modifierClientAnnuaire(Annuaire *annuaire);//auteur principal:Naim Zobri
void supprimerClient(Annuaire *annuaire);//auteur principal:Samia Mistoihi
void afficherTousClients(Annuaire *annuaire);//auteur principal:Naim Zobri
void rechercherClient(Annuaire *annuaire);//auteur principal:Naim Zobri
void filtrerClients(Annuaire *annuaire);//auteur principal:Naim Zobri
void viderTampon();//auteur principal:Samia Mistoihi
Client* rechercherClientParTelephone(Annuaire *annuaire, const char *telephone);//auteur principal:Nicolas Manesse
int comparerCodePostal(const void *a, const void *b);//auteur principal:Nicolas Manesse
int comparerVille(const void *a, const void *b);//auteur principal:Nicolas Manesse
int comparerNom(const void *a, const void *b);//auteur principal:Nicolas Manesse
int comparerPrenom(const void *a, const void *b);//auteur principal:Naim Zobri
int comparerTexteIgnoreCase(const char *str1, const char *str2);//auteur principal:Naim Zobri
#endif
