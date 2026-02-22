/*
 * Copyright (C) 2026 Loan Hadri, Godefroy Reynaud, Yoan Guerin, Paul Retourné
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <cstring>
#include <cstdlib>

#include "Options.h"

Options parseOptions(int argc, char* argv[]) {
	Options opts;
	opts.hasE = false;
	opts.hasG = false;
	opts.hasT = false;
	opts.heure = -1;
	opts.valid = true;
	opts.logFile = "";
	opts.dotFile = "";

	for (int i = 1; i < argc; ++i) {
		if (strcmp(argv[i], "-e") == 0) {
			opts.hasE = true;
		} else if (strcmp(argv[i], "-g") == 0) {
			if (i + 1 < argc && argv[i + 1][0] != '-') {
				opts.hasG = true;
				opts.dotFile = argv[++i];
			} else {
				opts.valid = false; // -g sans fichier
			}
		} else if (strcmp(argv[i], "-t") == 0) {
			if (i + 1 < argc && argv[i + 1][0] != '-') {
				opts.hasT = true;
				opts.heure = atoi(argv[++i]);
				if (opts.heure < 0 || opts.heure >= 24) {
					opts.valid = false; // heure invalide
				}
			} else {
				opts.valid = false; // -t sans heure
			}
		} else if (argv[i][0] != '-') {
			// Argument sans tiret = fichier .log
			opts.logFile = argv[i];
		} else {
			opts.valid = false; // Option inconnue
		}
	}

	// Le fichier .log est obligatoire
	if (opts.logFile.empty()) {
		opts.valid = false;
	}

	return opts;
}
