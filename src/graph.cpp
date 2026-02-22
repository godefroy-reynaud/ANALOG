/*
 * Copyright (C) 2026 Loan Hadri, Godefroy Reynaud, Yoan Guerin, Paul Retourné
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <functional>
#include <map>
#include <string>
#include <unordered_map>

#include "graph.h"
#include "node.h"

using namespace std;

int Graph::addLine(const string& src, const string& dest)
{
	if(!exists(dest)){
		graph[dest] = Node();
	}
	// Add the request to the Node
	graph[dest].addLine(src);
	return 0;
}

bool Graph::exists(const string& name) const
{
	if(graph.count(name) == 1){
		return true;
	}
	return false;
}

int Graph::genDotfile(ofstream& stream) const
{
	// Iterate over the graph
	for (const auto& node : graph){
		// For each node add a vertex between each of the source pages and itself.
		for (const auto& src : node.second.node){
			// format : "src.first" -> "node.first"[label="src.second"];
			// src.first = source name
			// node.first = destination name
			// src.second = number of requests
			stream <<
				"\"" <<
				src.first <<
				"\" -> \"" <<
				node.first <<
				"\"[label=\"" <<
				src.second <<
				"\"];\n";
		}
	}
	return 0;
}

int Graph::showTop10(ostream& stream) const
{
	// The multimap is sorted with the largest element first (max heap)
	multimap<int, string, greater<int>> top10;
	for(const auto& src : graph){
		int count = src.second.countAccess();
		top10.insert({count, src.first});
		// Keep only the 10 largest to reduce memory usage
		// (Uses around 72Kib less for anonyme.log according to Massif heap profiler)
		if(top10.size() > 10){
			top10.erase(--top10.end());
		}
	}
	for (auto const& it : top10) {
		// format : "page (n hits)"
		stream << it.second << " (" << it.first << " hits)\n";
	}
	return 0;
}

ofstream& operator<<(ofstream& stream, const Graph& graph)
{
	// Add the header for the .dot file
	stream << "digraph {\n";
	graph.genDotfile(stream);
	stream << "}\n";
	return stream;
}

ostream& operator<<(ostream& stream, const Graph& graph)
{
	graph.showTop10(stream);
	return stream;
}
