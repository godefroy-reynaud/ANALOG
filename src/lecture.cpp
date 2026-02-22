/*
 * Copyright (C) 2026 Loan Hadri, Godefroy Reynaud, Yoan Guerin, Paul Retourné
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <iostream>

#include "lecture.h"

using namespace std;


// Lit une ligne du fichier log et extrait :
// - Le referer (site qui envoie la requête)
// - La cible (ressource demandée)
// - L'heure de la requête
bool Lecture::ParseLine(LogInfo & info)
{
	string ligne;

	if (!std::getline(*this, ligne) || ligne.empty())
	{
		return false;
	}

	info.referer = extraireReferer(ligne);

	info.cible = extraireCible(ligne);
	if (optionE) {
		if (info.cible.find(".jpg") != string::npos ||
				info.cible.find(".jpeg") != string::npos ||
				info.cible.find(".jpe") != string::npos ||
				info.cible.find(".jfif") != string::npos ||
				info.cible.find(".png") != string::npos ||
				info.cible.find(".gif") != string::npos ||
				info.cible.find(".bmp") != string::npos ||
				info.cible.find(".svg") != string::npos ||
				info.cible.find(".webp") != string::npos ||
				info.cible.find(".tif") != string::npos ||
				info.cible.find(".tiff") != string::npos ||
				info.cible.find(".ico") != string::npos ||
				info.cible.find(".heif") != string::npos ||
				info.cible.find(".heic") != string::npos ||
				info.cible.find(".avif") != string::npos ||
				info.cible.find(".css") != string::npos ||
				info.cible.find(".scss") != string::npos ||
				info.cible.find(".less") != string::npos ||
				info.cible.find(".styl") != string::npos ||
				info.cible.find(".js") != string::npos ||
				info.cible.find(".mjs") != string::npos ||
				info.cible.find(".ts") != string::npos ||
				info.cible.find(".jsx") != string::npos ||
				info.cible.find(".tsx") != string::npos)
				{
					return this->ParseLine(info);
				}
	}

	info.heure = extraireHeure(ligne);
	if (optionH) {
		if (info.heure != heure){
			return this->ParseLine(info);
		}
	}

	return true;
}

// Ouvre le fichier log spécifié en utilisant le constructeur de ifstream
Lecture::Lecture(const Options & options)
    : ifstream(options.logFile.c_str())
{
	optionE = options.hasE;
	optionH = options.hasT;
	optionG = options.hasG;

	if (optionH) {
		heure = options.heure;
	}
#ifdef MAP
	cout << "Appel au constructeur de <Lecture>" << endl;
#endif
}

// Ferme le fichier s'il est encore ouvert
Lecture::~Lecture()
{
#ifdef MAP
	cout << "Appel au destructeur de <Lecture>" << endl;
#endif
	if (is_open())
	{
		close();
	}
}

// Le referer est entre les avant-derniers guillemets dans le format Apache :
// ... "referer" "user-agent"
// Exemple: "http://intranet-if.insa-lyon.fr/page1.html"
string Lecture::extraireReferer(const string & ligne)
{
	// Trouver l'avant-dernier bloc entre guillemets
	size_t dernierGuillemet = ligne.rfind('"');
	if (dernierGuillemet == string::npos || dernierGuillemet == 0)
	{
		return "#######";
	}

	size_t avantDernierGuillemet = ligne.rfind('"', dernierGuillemet - 1);
	if (avantDernierGuillemet == string::npos || avantDernierGuillemet == 0)
	{
		return "#######";
	}

	size_t finReferer = ligne.rfind('"', avantDernierGuillemet - 1);
	if (finReferer == string::npos || finReferer == 0)
	{
		return "#######";
	}

	size_t debutReferer = ligne.rfind('"', finReferer - 1);
	if (debutReferer == string::npos || debutReferer == 0)
	{
		return "#######";
	}


	string referer = ligne.substr(debutReferer + 1, finReferer - debutReferer - 1);

	// Extraire seulement la partie après le domaine si c'est une URL complète
	size_t posHttp = referer.find("http://");
	size_t posHttps = referer.find("https://");

	if (posHttp != string::npos || posHttps != string::npos)
	{
		// Trouver le premier / après le protocole et le domaine
		size_t posSlash = referer.find('/', posHttp != string::npos ? 7 : 8);
		if (posSlash != string::npos)
		{
			referer = referer.substr(posSlash);
		}
	}

	// Supprimer les paramètres de requête (après ?, ; ou #)
	size_t posQuestion = referer.find('?');
	if (posQuestion != string::npos)
	{
		referer = referer.substr(0, posQuestion);
	}

	size_t posSemicolon = referer.find(';');
	if (posSemicolon != string::npos)
	{
		referer = referer.substr(0, posSemicolon);
	}

	size_t posHash = referer.find('#');
	if (posHash != string::npos)
	{
		referer = referer.substr(0, posHash);
	}

	return referer;
}

// La cible est dans la requête HTTP, entre les premiers guillemets :
// "GET /page2.html HTTP/1.1"
// On extrait la partie après GET/POST/etc. et avant HTTP
string Lecture::extraireCible(const string & ligne)
{
	size_t debutRequete = ligne.find('"');
	if (debutRequete == string::npos)
	{
		return "#######";
	}

	size_t finRequete = ligne.find('"', debutRequete + 1);
	if (finRequete == string::npos)
	{
		return "#######";
	}

	string requete = ligne.substr(debutRequete + 1, finRequete - debutRequete - 1);

	// Extraire l'URL de la requête (entre la méthode et HTTP)
	size_t debutUrl = requete.find(' ');
	if (debutUrl == string::npos)
	{
		return "#######";
	}

	size_t finUrl = requete.find(' ', debutUrl + 1);
	if (finUrl == string::npos)
	{
		finUrl = requete.length();
	}

	string cible = requete.substr(debutUrl + 1, finUrl - debutUrl - 1);

	// Supprimer les paramètres de requête (après ?, ; ou #)
	size_t posQuestion = cible.find('?');
	if (posQuestion != string::npos)
	{
		cible = cible.substr(0, posQuestion);
	}

	size_t posSemicolon = cible.find(';');
	if (posSemicolon != string::npos)
	{
		cible = cible.substr(0, posSemicolon);
	}

	size_t posHash = cible.find('#');
	if (posHash != string::npos)
	{
		cible = cible.substr(0, posHash);
	}

	return cible;
}

// L'heure est dans les crochets : [08/Sep/2012:11:15:00 +0200]
// On cherche le caractère ':' après la date pour trouver l'heure
int Lecture::extraireHeure(const string & ligne)
{
	size_t debutCrochet = ligne.find('[');
	if (debutCrochet == string::npos)
	{
		return -1;
	}

	size_t finCrochet = ligne.find(']', debutCrochet);
	if (finCrochet == string::npos)
	{
		return -1;
	}

	string dateHeure = ligne.substr(debutCrochet + 1, finCrochet - debutCrochet - 1);

	// Trouver le premier ':' qui sépare la date de l'heure
	size_t posDeuxPoints = dateHeure.find(':');
	if (posDeuxPoints == string::npos || posDeuxPoints + 2 >= dateHeure.length())
	{
		return -1;
	}

	// Extraire les deux chiffres de l'heure
	string heureStr = dateHeure.substr(posDeuxPoints + 1, 2);
	// Extrait la timezone
	string timezoneOffset = dateHeure.substr(posDeuxPoints + 10, 3);

	// Calcule l'heure UTC avec modulo 24 pour gérer les débordements
	int heureUTC = stoi(heureStr) - stoi(timezoneOffset);
	// Applique modulo 24 pour ramener l'heure entre 0 et 23
	heureUTC = ((heureUTC % 24) + 24) % 24;
	return heureUTC;
}
