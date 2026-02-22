/*
 * Copyright (C) 2026 Loan Hadri, Godefroy Reynaud, Yoan Guerin, Paul Retourné
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef LECTURE_H
#define LECTURE_H

#include <fstream>
#include <string>

#include "Options.h"

struct LogInfo
{
	std::string referer;    // Site qui envoie la requête
	std::string cible;      // Site qui reçoit la requête
	int heure;              // Heure de la requête (0-23)
};

// Classe permettant de lire et parser des fichiers log au format Apache.
// Elle hérite de ifstream et ajoute une méthode parse_line pour extraire
// les informations importantes de chaque ligne du log.
class Lecture : public std::ifstream
{
public:
	// Parse une ligne du fichier de logs
	//
	// Lit la prochaine ligne du fichier log et extrait les informations
	// dans la structure LogInfo passée en paramètre.
	// Retourne true si une ligne a été lue avec succès, false sinon.
	// Contrat :
	// Le fichier doit être ouvert avant l'appel.
	bool ParseLine(LogInfo & info);

	// Constructeur qui ouvre le fichier log spécifié.
	//
	// @options: les options du programme
	Lecture(const Options & options);

	// Destructeur, ferme le fichier s'il est ouvert.
	virtual ~Lecture();

protected:
	// true si -e est spécifié
	bool optionE = false;
	// true -t est spécifié
	bool optionH = false;
	// Heure cible si optionH est true
	int heure = -1;
	// true si -g est spécifié
	bool optionG = false;

	// Extrait l'URL du referer de la ligne
	//
	// @ligne: la ligne a traiter
	std::string extraireReferer(const std::string & ligne);

	// Extrait la cible (ressource demandée) de la ligne
	//
	// @ligne: la ligne a traiter
	std::string extraireCible(const std::string & ligne);

	// Extrait l'heure de la requête
	//
	// @ligne: la ligne a traiter
	int extraireHeure(const std::string & ligne);
};

#endif // LECTURE_H
