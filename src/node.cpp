/*
 * Copyright (C) 2026 Loan Hadri, Godefroy Reynaud, Yoan Guerin, Paul Retourné
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <unordered_map>
#include <string>

#include "node.h"

int Node::addLine(const string& src){
	if (exists(src)){ // Si la source existe déjà, on incrémente son compteur
		node[src]++;
	}
	else{
		node[src] = 1;
	}
	return 0;
}

bool Node::exists(const string& name) const{
	if(node.count(name) == 1){
		return true;
	}
	return false;
}

int Node::countAccess() const
{
	int sum = 0;
	for (auto src = node.begin(); src != node.end(); src++){
		sum += src->second;
	}
	return sum;
}
