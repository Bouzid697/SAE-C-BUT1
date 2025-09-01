#ifndef FICHIER_H
#define FICHIER_H

#include "annuaire.h"

int chargerClient(Client *client, const char *ligne);
void chargerAnnuaire(const char *nomFichier, Annuaire *annuaire);
int sauvegarderAnnuaire(const char *nomFichier, Annuaire *annuaire);
#endif
