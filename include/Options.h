/*
 * Copyright (C) 2026 Loan Hadri, Godefroy Reynaud, Yoan Guerin, Paul Retourné
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef OPTIONS_H
#define OPTIONS_H

#include <string>

struct Options {
	std::string logFile;      // Fichier .log (obligatoire)
	bool hasE;                // Option -e présente
	bool hasG;                // Option -g présente
	std::string dotFile;      // Fichier .dot si -g
	bool hasT;                // Option -t présente
	int heure;                // Heure si -t
	bool valid;               // Parsing réussi
};

Options parseOptions(int argc, char* argv[]);

#endif
