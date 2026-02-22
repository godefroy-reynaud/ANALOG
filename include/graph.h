/*
 * Copyright (C) 2026 Loan Hadri, Godefroy Reynaud, Yoan Guerin, Paul Retourné
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef GRAPH_H
#define GRAPH_H

#include <fstream>
#include <unordered_map>
#include <string>

#include "node.h"

using namespace std;

// The graph of requests
class Graph{
	public:
		Graph(){}
		virtual ~Graph(){}

		// Add a new line of data to the graph.
		//
		// If either src or dest does not exist they are created.
		// @src : the source of the request
		// @dest : the destination of the request
		int addLine(const string& src, const string& dest);

		friend ofstream& operator<<(ofstream& stream, const Graph& graph);
		friend ostream& operator<<(ostream& stream, const Graph& graph);

	protected:
		// Contains the graph itself.
		//
		// Each string is the name of a page and each Node contains a list of the pages
		// that made requests to this one and how many were made.
		unordered_map<string, Node> graph;

		// Returns true if a Node name exists in the graph.
		//
		// @name : the name to check existence of
		bool exists(const string& name) const;

		// Generates the .dot file and output it to stream
		int genDotfile(ofstream& stream) const;

		// Computes the top 10 and displays it on stream
		int showTop10(ostream& stream) const;
};

// Calls graph.genDotfile to put the content on the stream
ofstream& operator<<(ofstream& stream, const Graph& graph);

// Calls graph.showTop10 to display the top 10 hits
ostream& operator<<(ostream& stream, const Graph& graph);

#endif /* GRAPH_H */
