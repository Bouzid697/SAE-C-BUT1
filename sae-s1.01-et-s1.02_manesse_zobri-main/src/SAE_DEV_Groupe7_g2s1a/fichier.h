#ifndef FICHIER_H
#define FICHIER_H

#include "annuaire.h"

int chargerClient(Client *client, const char *ligne);//auteur principal:Nicolas Manesse
void chargerAnnuaire(const char *nomFichier, Annuaire *annuaire);//auteur principal:Nicolas Manesse
int sauvegarderAnnuaire(const char *nomFichier, Annuaire *annuaire);//auteur principal:Nicolas Manesse
#endif
