/*
 * Copyright (C) 2026 Loan Hadri, Godefroy Reynaud, Yoan Guerin, Paul Retourné
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef NODE_H
#define NODE_H

#include <string>
#include <unordered_map>

using namespace std;

// A Node in the requests graph
class Node {
	public:
		Node(){}

		virtual ~Node(){}

		// Add a new line of data to the Node.
		//
		// This counts the number of request made from each @src to this Node.
		// @src : the node from which a request was made
		int addLine(const string& src);

		// Returns the number of access to the node
		int countAccess() const;

		friend class Graph;

	protected:

		// Store how many requests are made from each node
		unordered_map<string, int> node;

		// Returns true if name exists in the Node.
		//
		// If @name exists it means that at least one request have been made from it.
		// @name : The name of the node to look for.
		bool exists(const string& name) const;
};

#endif /* NODE_H */
