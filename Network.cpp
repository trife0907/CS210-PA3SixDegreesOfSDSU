#include "Network.h"
#include <iostream>

// ===================== GIVEN HELPERS (do not change) =====================

// Reads the next line that is not blank.
// Spaces at the start of the line are removed.
// Returns false when the file has no more lines.
bool Network::nextLine(std::ifstream& in, std::string& line) {
    std::string raw;
    while (std::getline(in, raw)) {
        int start = 0;
        while (start < (int)raw.size() && (raw[start] == ' ' || raw[start] == '\t')) {
            start++;
        }
        line = raw.substr(start);
        // Files saved on Windows can end each line with an extra '\r'.
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line = line.substr(0, line.size() - 1);
        }
        if (!line.empty()) {
            return true;
        }
    }
    return false;
}

// Splits a line at its first space.
// splitFirst("FRIENDS Ava Ben", first, rest) gives first = "FRIENDS", rest = "Ava Ben".
// If there is no space, rest is "".
void Network::splitFirst(const std::string& line, std::string& first, std::string& rest) const {
    int space = (int)line.find(' ');
    if (space < 0) {
        first = line;
        rest = "";
        return;
    }
    first = line.substr(0, space);
    rest = line.substr(space + 1);
}

// The vertex number for name, or -1 if name is not in the network.
// Uses count and at, not [], because [] would ADD name if it is missing.
int Network::indexOf(const std::string& name) const {
    if (index_.count(name) == 0) {
        return -1;
    }
    return index_.at(name);
}

// ===================== SETUP =====================

// TODO 6: make people_ an array of MAX_PEOPLE pointers, all nullptr.
// graph_ needs room for MAX_PEOPLE vertices.
Network::Network() : people_(nullptr), graph_(MAX_PEOPLE) {
    people_ = new Person*[MAX_PEOPLE];

    for (int i = 0; i < MAX_PEOPLE; i++) {
        people_[i] = nullptr;
    }
}

// TODO 7: free every Person and the people_ array.
// (graph_ and index_ clean up after themselves.)
Network::~Network() {
    for (int i = 0; i < MAX_PEOPLE; i++) {
        delete people_[i];
    }
    delete[] people_;
}

// TODO 8: open the network file and build the network.
//   The file has two kinds of lines:
//     PERSON <name> <bio>     name is one word. bio is the rest of the line.
//     FRIENDS <name> <name>
//   - If the file will not open, print exactly:
//       Error: could not open file <fileName>
//   - For PERSON: if the name is already in the network, print exactly:
//       Error: <name> is listed twice.
//     Otherwise add a vertex, make the Person, and store name -> vertex in index_.
//   - For FRIENDS: if either name is not in the network, print exactly:
//       Error: <name> is not in the network.
//     If the friendship is to yourself or is listed twice, print exactly:
//       Error: bad friendship <name> <name>.
//   - Any other line: print exactly:
//       Error: unknown line: <line>
//   - Return false right after printing any error. Return true at the end.
bool Network::load(const std::string& fileName) {
    std::ifstream in(fileName);

    if (!in.is_open()) { // File doesn't open
        std::cout << "Error: could not open file " << fileName << std::endl;
        return false;
    }

    std::string line;
    std::string first;
    std::string rest;

    while (nextLine(in, line)) {
        splitFirst(line, first, rest);

        if (first == "PERSON") {
            std::string name;
            std::string bio;
            splitFirst(rest, name, bio);

            // Name is already in network
            if (indexOf(name) != -1) {
                std::cout << "Error: " << name << " is listed twice." << std::endl;
                return false;
            }

            int vertex = graph_.addVertex(); // Add vertex
            people_[vertex] = new Person(name, bio); // Update people array
            index_[name] = vertex; // Store name and vertex

        } else if (first == "FRIENDS") {
            std::string name1;
            std::string name2;
            splitFirst(rest, name1, name2);

            // Check if names are in the network
            if (indexOf(name1) == -1) {
                std::cout << "Error: " << name1 << " is not in the network." << std::endl;
                return false;
            }
            if (indexOf(name2) == -1) {
                std::cout << "Error: " << name2 << " is not in the network." << std::endl;
                return false;
            }

            // Check if names are the same or friendship listed twice, adds an edge if not
            if (!graph_.addEdge(indexOf(name1), indexOf(name2))) {
                std::cout << "Error: bad friendship " << name1 << " " << name2 << "." << std::endl;
                return false;
            }
        } else {
            std::cout << "Error: unknown line: " << line << std::endl; // Any other line
            return false;
        }
    }

    return true;
}

// ===================== SEARCHING =====================

// TODO 9: breadth-first search from start.
//   When it finishes:
//     dist[v]   is the fewest friendships from start to v, or -1 if v cannot be reached.
//     parent[v] is the vertex BFS came from to reach v, or -1 for start and unreached vertices.
//   - Use Queue<int>. enqueue(new int(v)). Every pointer you dequeue, you delete.
//   - Visit neighbors in the order neighbors() gives them.
void Network::bfs(int start, int* parent, int* dist) const {
    // Initialize both arrays to -1
    for (int i = 0; i < graph_.numVertices(); i++) {
        parent[i] = -1;
        dist[i] = -1;
    }

    Queue<int> q;
    dist[start] = 0; // Set distance from start to itself = 0
    q.enqueue(new int(start));

    while (!q.isEmpty()) {
        int* u = q.dequeue();

        Node<int>* chain = graph_.neighbors(*u);

        while (chain != nullptr) { // Walk down the list of friends
            int v = *(chain->data); // Vertex of neighbor

            if (dist[v] == -1) { // First time we see v
                dist[v] = dist[*u] + 1; // Distance = u's distance + 1
                parent[v] = *u; // Parent = u
                q.enqueue(new int(v)); // Enqueue the new vertex to explore it later
            }

            chain = chain->next;
        }

        delete u;
    }
}

// TODO 10: print how a and b are connected.
//   - If a name is not in the network, print exactly (check a first):
//       Error: <name> is not in the network.
//   - If a and b are the same person, print exactly:
//       That is the same person.
//   - If there is no path, print exactly:
//       <a> and <b> are not connected.
//   - Otherwise print exactly two lines:
//       Degrees of separation: <d>
//       Path: <a> -> <name> -> ... -> <b>
//   Hint: parent[] walks the path BACKWARD, from b to a.
void Network::degreesOfSeparation(const std::string& a, const std::string& b) const {
    // Check names are in the network
    if (indexOf(a) == -1) {
        std::cout << "Error: " << a << " is not in the network." << std::endl;
        return;
    }
    if (indexOf(b) == -1) {
        std::cout << "Error: " << b << " is not in the network." << std::endl;
        return;
    }

    // Check if a and b are the same person
    if (a == b) {
        std::cout << "That is the same person." << std::endl;
        return;
    }

    // Get vertices of a and b
    int start = indexOf(a);
    int end = indexOf(b);

    // Allocate arrays
    int* parent = new int[graph_.numVertices()];
    int* dist = new int[graph_.numVertices()];

    bfs(start, parent, dist); // Run BFS with a as the start

    // There is no path between a and b
    if (dist[end] == -1) {
        std::cout << a << " and " << b << " are not connected." << std::endl;
        delete[] parent;
        delete[] dist;
        return;
    }

    std::cout << "Degrees of separation: " << dist[end] << std::endl;

    int* temp = new int[dist[end] + 1]; // Create temporary array to hold path
    temp[0] = end; // Start backwards with b
    int p = parent[end]; // Get parent of b

    // Repeat for the rest of the array
    for (int i = 1; i < dist[end] + 1; i++) {
        temp[i] = p;
        p = parent[p];
    }

    // Print the array backwards
    std::cout << "Path: ";
    for (int i = dist[end]; i >= 1; i--) {
        std::string name = people_[temp[i]]->getName();
        std::cout << name << " -> ";
    }
    std::cout << people_[temp[0]]->getName() << std::endl;

    // Delete arrays
    delete[] parent;
    delete[] dist;
    delete[] temp;
}

// TODO 11: suggest new friends for name: friends of friends who are not
// already friends with name, and are not name.
//   - If name is not in the network, print exactly:
//       Error: <name> is not in the network.
//   - Otherwise print:
//       Friend suggestions for <name>:
//     then one line per suggestion, in vertex order (the order people appear in the file):
//         <suggestion> (<k> mutual)
//     where k is how many friends they share with name.
//     If there are none, print:
//         (none)
void Network::suggestFriends(const std::string& name) const {
    if (indexOf(name) == -1) {
        std::cout << "Error: " << name << " is not in the network." << std::endl;
        return;
    }

    int start = indexOf(name);

    // Allocate new array for number of mutual friends, initialize slots to 0
    int* mutuals = new int[graph_.numVertices()];
    for (int i = 0; i < graph_.numVertices(); i++) {
        mutuals[i] = 0;
    }

    Node<int>* startChain = graph_.neighbors(start);

    // Walk the list of friends
    while (startChain != nullptr) {
        Node<int>* friendChain = graph_.neighbors(*(startChain->data));

        // Walk the list of friends of friends
        while (friendChain != nullptr) {
            int friendOfFriend = *(friendChain->data);

            // Only increment if the friend of friend is not the starting person and they aren't already friends
            if (friendOfFriend != start && !graph_.hasEdge(friendOfFriend, start))
                mutuals[friendOfFriend]++;

            friendChain = friendChain->next;
        }

        startChain = startChain->next;
    }

    std::cout << "Friend suggestions for " << name << ":" << std::endl;

    bool suggestionsFound = false; // Keep track if there are any suggestions

    // Iterate through the array of mutuals and suggest friends if there are friends in common
    for (int i = 0; i < graph_.numVertices(); i++) {
        if (mutuals[i] > 0) {
            std::cout << "  " << people_[i]->getName() << " (" << mutuals[i] << " mutual)" << std::endl;
            suggestionsFound = true;
        }
    }

    // No suggestions found
    if (!suggestionsFound)
        std::cout << "  (none)" << std::endl;

    delete[] mutuals;
}

// ===================== GROUPS =====================

// TODO 12: depth-first search. Give v and everyone reachable from v the same groupNumber.
//   - Must be recursive.
//   - group[w] is 0 if w has not been given a group yet.
void Network::markGroup(int v, int* group, int groupNumber) const {
    group[v] = groupNumber; // Add v to the group

    Node<int>* chain = graph_.neighbors(v);
    while (chain != nullptr) {
        // If friend hasn't been seen yet, run DFS on them
        if (group[*(chain->data)] == 0)
            markGroup(*chain->data, group, groupNumber);

        chain = chain->next;
    }
}

// TODO 13: print every friend group.
//   - Groups are numbered 1, 2, 3, ... Start a new group at the first person,
//     in vertex order, who does not have a group yet.
//   - Print exactly:
//       Friend groups: <count>
//     then one line per group:
//       Group <g> (<size>): <name>, <name>, ...
//     with names in vertex order.
void Network::friendGroups() const {
    int groupCount = 1; // Group counter

    // Allocate array and set slots to 0
    int* group = new int[graph_.numVertices()];
    for (int i = 0; i < graph_.numVertices(); i++)
        group[i] = 0;

    // Start forming groups
    for (int i = 0; i < graph_.numVertices(); i++) {
        if (group[i] == 0)
            markGroup(i, group, groupCount++);
    }

    std::cout << "Friend groups: " << groupCount - 1 << std::endl;

    // Iterate through all the groups
    for (int i = 1; i < groupCount; i++) {
        int size = 0;

        // Find the size of the group
        for (int j = 0; j < graph_.numVertices(); j++) {
            if (group[j] == i)
                size++;
        }

        std::cout << "Group " << i << " (" << size << "): ";

        bool first = true; // Check if we are printing the first name in the group
        for (int k = 0; k < graph_.numVertices(); k++) {
            if (group[k] == i) {
                if (first) {
                    std::cout << people_[k]->getName();
                    first = false;
                } else {
                    std::cout << ", " << people_[k]->getName();
                }
            }
        }
        std::cout << std::endl;
    }

    delete[] group;
}

// ===================== STATS =====================

// GIVEN. Uses your Graph.
void Network::printStats() const {
    int n = graph_.numVertices();
    std::cout << "People: " << n << std::endl;
    std::cout << "Friendships: " << graph_.numEdges() << std::endl;
    int best = -1;
    for (int v = 0; v < n; v++) {
        if (best == -1 || graph_.degree(v) > graph_.degree(best)) {
            best = v;
        }
    }
    if (best != -1) {
        std::cout << "Most friends: " << *people_[best] << " with " << graph_.degree(best) << std::endl;
    }
    std::cout << "Names in index: " << index_.size() << std::endl;
}

// EXTRA CREDIT. Replace the line below. See the assignment PDF, Section 9.
void Network::hashReport() const {
    std::cout << "Names: " << index_.size() << std::endl;
    std::cout << "Buckets: " << index_.bucket_count() << std::endl;
    std::cout << "Load factor: " << index_.load_factor() << std::endl;

    int longestChain = 0;
    // Iterate through all the buckets in search of non-empty buckets
    for (int i = 0; i < index_.bucket_count(); i++) {
        if (index_.bucket_size(i) != 0) {
            std::cout << "Bucket " << i << ": ";

            // Print hashtags
            for (int j = 0; j < index_.bucket_size(i); j++) {
                std::cout << "#";
            }

            // Iterate through vertices and print the names in the current bucket
            for (int k = 0; k < graph_.numVertices(); k++) {
                std::string name = people_[k]->getName();
                int bucket = index_.bucket(name);

                if (i == bucket)
                    std::cout << " " << name;
            }
            std::cout << std::endl;
        }

        // Update longest chain
        if (index_.bucket_size(i) > longestChain)
            longestChain = index_.bucket_size(i);
    }

    std::cout << "Longest chain: " << longestChain << std::endl;
}