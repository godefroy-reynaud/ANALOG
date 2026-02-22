/*
 * Copyright (C) 2026 Loan Hadri, Godefroy Reynaud, Yoan Guerin, Paul Retourné
 * SPDX-License-Identifier: GPL-3.0-or-later
 */


#include <iostream>
#include "lecture.h"
#include "graph.h"
#include "Options.h"
using namespace std;

int main( int argc, char* argv[] )
{
	Options opts = parseOptions(argc, argv);
	if (!opts.valid) {
		cerr << "Usage: " << argv[0] << " [-e] [-g dotfile] [-t heure] logfile" << endl;
		cerr << "       heure doit etre comprise entre 0 et 23" << endl;
		return 1;
	}

	Lecture logFile(opts);
	if(!logFile.is_open()){
		cerr << "Erreur: impossible d'ouvrir le fichier " << opts.logFile << endl;
		return 1;
	}

	LogInfo info;
	Graph graph;

	// Lire et parser chaque ligne du fichier log
	while (logFile.ParseLine(info))
	{
		graph.addLine(info.referer, info.cible);
	}

	cout << graph;

	if (opts.hasG)
	{
		ofstream FichierGraph(opts.dotFile);
		FichierGraph << graph;
	}


	return 0;
}
